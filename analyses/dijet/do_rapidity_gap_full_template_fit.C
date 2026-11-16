#include "../../cms_palette.h"

#include "RooRealVar.h"
#include "RooDataHist.h"
#include "RooHistPdf.h"
#include "RooAddPdf.h"
#include "RooArgList.h"
#include "RooArgSet.h"
#include "RooFitResult.h"
#include "RooAbsData.h"
#include "RooGlobalFunc.h"
#include "RooMsgService.h"

void draw_header()
{
    TLatex *cms = new TLatex();
    cms->SetNDC();
    cms->SetTextAlign(11);
    cms->SetTextSize(24);
    cms->DrawLatex(0.15, 0.92, "#bf{CMS} #it{Internal}");

    TLatex *data = new TLatex();
    data->SetNDC();
    data->SetTextAlign(31);
    data->SetTextSize(24);
    data->DrawLatex(0.8, 0.92, "2023 PbPb (5.36 TeV)");
}

void draw_header_simulation()
{
    TLatex *cms = new TLatex();
    cms->SetNDC();
    cms->SetTextAlign(11);
    cms->SetTextSize(24);
    cms->DrawLatex(0.15, 0.92, "#bf{CMS} #it{Internal Simulation}");

    TLatex *data = new TLatex();
    data->SetNDC();
    data->SetTextAlign(31);
    data->SetTextSize(24);
    data->DrawLatex(0.8, 0.92, "PYTHIA8 (Pb-#gamma 5.36 TeV)");
}

// ------------------------------------------------------------------ //
//
//  Template fit of the *smaller* gap (y axis of the _sl histograms):
//      data = f_diff * diffraction + f_QCD * QCD + f_gg * gmgm2qqbar
//      f_diff + f_QCD + f_gg = 1
//  The larger gap (z axis) is only used for the cut  larger gap >= detaMin.
//  All distributions are normalized to unit area inside the fit range,
//  so the f's are shape fractions.
//
//  Two minimizers:
//    "roofit" : RooFit chi2 fit (RooHistPdf + RooAddPdf with recursive
//               fractions), Minuit/Migrad. Uses the data bin errors only.
//               Errors on the three fractions are propagated from the
//               covariance matrix.
//    "grid"   : custom chi2 scan of (f_diff, f_QCD) on a regular grid
//               (f_gg = 1 - f_diff - f_QCD). The uncertainty on each
//               fraction is the range of its *profiled* chi2 (minimum
//               over the other fractions) with chi2 < chi2_min + 1.
//               Optionally includes the MC template stat. errors.
//
//  In both cases the chi2 scan is also stored for the chi2 canvases.
//
// ------------------------------------------------------------------ //
struct FitConfig {
    TString method = "grid";         // "grid" or "roofit"
    int     nsteps = 200;            // grid: steps per fraction in [0,1] (nsteps^2/2 points in total)
    bool    useTemplateErrors = true; // grid: include template stat. errors in the chi2
    double  xmin = 0.;               // fit range in delta eta
    double  xmax = 5.;
};

struct FitResult {
    double f[3]    = {0., 0., 0.};   // f_diff, f_QCD, f_gg
    double ferr[3] = {0., 0., 0.};
    double chi2 = 0.;
    int    ndf = 0;
    bool   ok = false;
    TH2D   *hchi2 = nullptr;         // chi2 vs (f_diff, f_QCD), for the chi2 canvas
    TGraph *gprof[3] = {nullptr, nullptr, nullptr}; // profiled chi2 vs f_diff, f_QCD, f_gg
    TString uid;                     // histogram name (+ cut tag), used in the chi2 file name
};

// names of the templates (for legends and text)
const char *tmpl_name[3]  = {"Diffraction", "QCD", "#gamma#gamma#rightarrowq#bar{q}"};
const char *frac_label[3] = {"f_{diff}", "f_{QCD}", "f_{#gamma#gamma}"};

// bins of h covered by the fit range
void get_fit_bins(const TH1D *h, double xmin, double xmax, int &b1, int &b2)
{
    b1 = h->GetXaxis()->FindBin(xmin + 1e-6);
    b2 = h->GetXaxis()->FindBin(xmax - 1e-6);
}

// ------------------------------------------------------------------ //
//
//  Get the normalized 1D projection of the smaller gap (y axis) of a
//  3D histogram (x = dijet y, y = smaller gap, z = larger gap),
//  integrated over the y range.
//  If zMin > 0, only events with larger gap (z axis) >= zMin are kept
//  *before* projecting.
//  The projection is normalized to unit area inside the fit range.
//
// ------------------------------------------------------------------ //
bool get_smaller_gap_projection(TFile *fin, TString hname, TString tag,
                                bool useYRange, double yMin, double yMax,
                                double zMin, double fitXmin, double fitXmax,
                                TH1D *&h)
{
    TH3F *h3 = (TH3F *) fin->Get(hname);
    if (!h3) {
        std::cout << "ERROR: could not find " << hname << " in " << fin->GetName() << std::endl;
        return false;
    }

    if (useYRange) h3->GetXaxis()->SetRangeUser(yMin, yMax);
    if (zMin > 0.) h3->GetZaxis()->SetRangeUser(zMin, h3->GetZaxis()->GetXmax());

    TString cuttag = (zMin > 0.) ? Form("_zMin%g", zMin) : "";
    h = (TH1D *) h3->Project3D("y");
    h->SetName(hname+"_proj_"+tag+cuttag);

    // restore full range on the 3D histogram
    h3->GetXaxis()->SetRange(0, 0);
    h3->GetZaxis()->SetRange(0, 0);

    int b1, b2;
    get_fit_bins(h, fitXmin, fitXmax, b1, b2);
    double integral = h->Integral(b1, b2);
    if (integral <= 0.) {
        std::cout << "ERROR: empty projection " << h->GetName() << " in the fit range" << std::endl;
        return false;
    }
    h->Scale(1. / integral);
    h->SetTitle("");
    h->GetXaxis()->SetTitle("#Delta#eta");
    h->GetYaxis()->SetTitle("Normalized entries per event");
    h->GetXaxis()->SetRangeUser(0., 5.);
    return true;
}

// ------------------------------------------------------------------ //
//  Copy the fit-range bins of a histogram into a histogram with bins 1..N
//  (so the fit only sees the fit range).
// ------------------------------------------------------------------ //
TH1D *extract_fit_range(const TH1D *h, TString name, double xmin, double xmax)
{
    int b1, b2;
    get_fit_bins(h, xmin, xmax, b1, b2);
    int N = b2 - b1 + 1;
    TH1D *hc = new TH1D(name, name, N, 0., N);
    for (int b=b1; b<=b2; b++) {
        hc->SetBinContent(b-b1+1, h->GetBinContent(b));
        hc->SetBinError(b-b1+1, h->GetBinError(b));
    }
    return hc;
}

// ------------------------------------------------------------------ //
//  chi2 of  f1*h1 + f2*h2 + f3*h3  with respect to hd
//  (bins with zero variance are skipped)
// ------------------------------------------------------------------ //
double compute_chi2(const TH1D *hd, const TH1D *h1, const TH1D *h2, const TH1D *h3,
                    double f1, double f2, double f3,
                    bool useTemplateErrors, int &nused)
{
    double chi2 = 0.;
    nused = 0;
    for (int b=1; b<=hd->GetNbinsX(); b++) {
        double model = f1 * h1->GetBinContent(b) + f2 * h2->GetBinContent(b) + f3 * h3->GetBinContent(b);
        double var = std::pow(hd->GetBinError(b), 2);
        if (useTemplateErrors) {
            var += f1*f1 * std::pow(h1->GetBinError(b), 2)
                 + f2*f2 * std::pow(h2->GetBinError(b), 2)
                 + f3*f3 * std::pow(h3->GetBinError(b), 2);
        }
        if (var <= 0.) continue;
        chi2 += std::pow(hd->GetBinContent(b) - model, 2) / var;
        nused++;
    }
    return chi2;
}

// ------------------------------------------------------------------ //
//  chi2 scan on the grid  f_diff = i/n, f_QCD = j/n, f_gg = 1 - f_diff - f_QCD
//  (i + j <= n). Fills r.hchi2 and the profiled chi2 graphs r.gprof, and
//  sets r.f / r.ferr to the grid minimum / the profile "chi2_min + 1" ranges
//  (these are the results of the "grid" method).
// ------------------------------------------------------------------ //
void scan_chi2(const TH1D *hd, const TH1D *h1, const TH1D *h2, const TH1D *h3,
               const FitConfig &cfg, bool useTemplateErrors, TString uid, FitResult &r)
{
    int n = std::max(cfg.nsteps, 10);
    int nused = 0;

    r.hchi2 = new TH2D("hchi2_"+uid, "", n+1, -0.5/n, 1.+0.5/n, n+1, -0.5/n, 1.+0.5/n);
    r.hchi2->SetDirectory(nullptr);

    std::vector<std::vector<double>> prof(3, std::vector<double>(n+1, 1e300));
    double best = 1e300;
    int ibest = 0, jbest = 0;
    for (int i=0; i<=n; i++) {
        for (int j=0; j<=n-i; j++) {
            int k = n - i - j;
            double c = compute_chi2(hd, h1, h2, h3, (double) i/n, (double) j/n, (double) k/n,
                                    useTemplateErrors, nused);
            r.hchi2->SetBinContent(i+1, j+1, c);
            prof[0][i] = std::min(prof[0][i], c);
            prof[1][j] = std::min(prof[1][j], c);
            prof[2][k] = std::min(prof[2][k], c);
            if (c < best) { best = c; ibest = i; jbest = j; }
        }
    }

    int kbest = n - ibest - jbest;
    int idx[3] = {ibest, jbest, kbest};
    for (int t=0; t<3; t++) {
        r.gprof[t] = new TGraph(n+1);
        r.gprof[t]->SetName(Form("gprof%d_", t)+uid);
        for (int k=0; k<=n; k++) r.gprof[t]->SetPoint(k, (double) k/n, prof[t][k]);

        // uncertainty: range of the fraction with profiled chi2 <= chi2_min + 1
        int klo = idx[t], khi = idx[t];
        while (klo > 0 && prof[t][klo-1] <= best + 1.) klo--;
        while (khi < n && prof[t][khi+1] <= best + 1.) khi++;

        r.f[t] = (double) idx[t] / n;
        r.ferr[t] = std::max(0.5 * (double)(khi - klo) / n, 0.5 / n);
    }
}

// ------------------------------------------------------------------ //
//  Option 2: RooFit chi2 fit with Minuit (data errors only)
//  Recursive fractions:  a*p1 + (1-a)*(b*p2 + (1-b)*p3), a,b in [0,1],
//  so the three fractions are always physical:
//      f_diff = a,  f_QCD = (1-a)*b,  f_gg = (1-a)*(1-b)
//  Errors are propagated from the covariance matrix of (a, b).
// ------------------------------------------------------------------ //
bool fit_roofit(TH1D *hd, TH1D *h1, TH1D *h2, TH1D *h3, TString uid, double f[3], double ferr[3])
{
    using namespace RooFit;
    RooMsgService::instance().setGlobalKillBelow(RooFit::WARNING);

    int nb = hd->GetNbinsX();
    RooRealVar x(("x_"+uid).Data(), "x", 0., (double) nb);
    x.setBins(nb);

    RooDataHist dh_data(("dh_data_"+uid).Data(), "data",         RooArgList(x), Import(*hd));
    RooDataHist dh_1   (("dh_1_"+uid).Data(),    "diffraction",  RooArgList(x), Import(*h1));
    RooDataHist dh_2   (("dh_2_"+uid).Data(),    "qcd",          RooArgList(x), Import(*h2));
    RooDataHist dh_3   (("dh_3_"+uid).Data(),    "gmgm2qqbar",   RooArgList(x), Import(*h3));

    RooHistPdf pdf_1(("pdf_1_"+uid).Data(), "diffraction", RooArgSet(x), dh_1, 0);
    RooHistPdf pdf_2(("pdf_2_"+uid).Data(), "qcd",         RooArgSet(x), dh_2, 0);
    RooHistPdf pdf_3(("pdf_3_"+uid).Data(), "gmgm2qqbar",  RooArgSet(x), dh_3, 0);

    RooRealVar a(("a_"+uid).Data(), "diffraction fraction",             0.33, 0., 1.);
    RooRealVar b(("b_"+uid).Data(), "qcd fraction of the remainder",    0.5,  0., 1.);
    RooAddPdf model(("model_"+uid).Data(), "diffraction + qcd + gmgm2qqbar",
                    RooArgList(pdf_1, pdf_2, pdf_3), RooArgList(a, b), kTRUE);

    RooFitResult *res = model.chi2FitTo(dh_data,
                                        DataError(RooAbsData::SumW2),
                                        Minimizer("Minuit", "Migrad"),
                                        Save(), PrintLevel(-1));
    if (!res) return false;
    bool ok = (res->status() == 0);
    if (!ok) std::cout << "WARNING: Minuit status = " << res->status() << " for " << uid << std::endl;

    double av = a.getVal(), bv = b.getVal();
    f[0] = av;
    f[1] = (1. - av) * bv;
    f[2] = (1. - av) * (1. - bv);

    // error propagation with the covariance matrix of (a, b)
    const TMatrixDSym &C = res->covarianceMatrix();
    int ia = res->floatParsFinal().index(a.GetName());
    int ib = res->floatParsFinal().index(b.GetName());
    if (C.GetNrows() >= 2 && ia >= 0 && ib >= 0) {
        double Caa = C(ia, ia), Cbb = C(ib, ib), Cab = C(ia, ib);
        // gradients of (f_diff, f_QCD, f_gg) with respect to (a, b)
        double ga[3] = {1., -bv, -(1. - bv)};
        double gb[3] = {0., 1. - av, -(1. - av)};
        for (int t=0; t<3; t++) {
            double var = ga[t]*ga[t]*Caa + gb[t]*gb[t]*Cbb + 2.*ga[t]*gb[t]*Cab;
            ferr[t] = std::sqrt(std::max(var, 0.));
        }
    } else {
        std::cout << "WARNING: no covariance matrix for " << uid << ", errors are not propagated" << std::endl;
        ok = false;
    }
    delete res;
    return ok;
}

// ------------------------------------------------------------------ //
//  Run the fit (data, diffraction, QCD and gmgm2qqbar templates)
//  and scan the chi2 as a function of the fractions (same definition as
//  the fit for "grid"; data errors only for "roofit").
// ------------------------------------------------------------------ //
FitResult run_fit(const TH1D *hd, const TH1D *h1, const TH1D *h2, const TH1D *h3,
                  const FitConfig &cfg, TString uid)
{
    FitResult r;
    TH1D *cd = extract_fit_range(hd, "cd_"+uid, cfg.xmin, cfg.xmax);
    TH1D *c1 = extract_fit_range(h1, "c1_"+uid, cfg.xmin, cfg.xmax);
    TH1D *c2 = extract_fit_range(h2, "c2_"+uid, cfg.xmin, cfg.xmax);
    TH1D *c3 = extract_fit_range(h3, "c3_"+uid, cfg.xmin, cfg.xmax);

    bool tmplErr = (cfg.method != "roofit") && cfg.useTemplateErrors;

    // grid scan (always: it is also what the chi2 canvas shows)
    scan_chi2(cd, c1, c2, c3, cfg, tmplErr, uid, r);
    r.ok = true;

    // RooFit overrides the fractions and their errors
    if (cfg.method == "roofit") r.ok = fit_roofit(cd, c1, c2, c3, uid, r.f, r.ferr);

    int nused = 0;
    r.chi2 = compute_chi2(cd, c1, c2, c3, r.f[0], r.f[1], r.f[2], tmplErr, nused);
    r.ndf = nused - 2; // three templates, two free parameters

    delete cd;
    delete c1;
    delete c2;
    delete c3;
    return r;
}

// ------------------------------------------------------------------ //
//
//  One canvas for one 3D histogram (_sl): data, scaled MC templates and
//  total fit of the smaller gap.
//  zMin > 0 additionally requires the larger gap (z axis) >= zMin.
//  Returns the fit result (with the chi2 scan).
//
// ------------------------------------------------------------------ //
FitResult draw_template_fit_canvas(TFile *f_data, TFile *f_diff, TFile *f_qcd, TFile *f_gg,
                                   TString hname, TString xlab, TString zlab,
                                   TString outtag, bool isData, const FitConfig &cfg,
                                   bool useYRange, double yMin, double yMax,
                                   double zMin = -1.)
{
    bool useZCut = (zMin > 0.);
    TString cuttag = useZCut ? Form("_detaMin%g", zMin) : "";
    TString uid = hname + cuttag;

    TH1D *hd = nullptr, *h1 = nullptr, *h2 = nullptr, *h3 = nullptr;
    if (!get_smaller_gap_projection(f_data, hname, "data", useYRange, yMin, yMax, zMin, cfg.xmin, cfg.xmax, hd)) return FitResult();
    if (!get_smaller_gap_projection(f_diff, hname, "diff", useYRange, yMin, yMax, zMin, cfg.xmin, cfg.xmax, h1)) return FitResult();
    if (!get_smaller_gap_projection(f_qcd,  hname, "qcd",  useYRange, yMin, yMax, zMin, cfg.xmin, cfg.xmax, h2)) return FitResult();
    if (!get_smaller_gap_projection(f_gg,   hname, "gg",   useYRange, yMin, yMax, zMin, cfg.xmin, cfg.xmax, h3)) return FitResult();

    // fit
    FitResult res = run_fit(hd, h1, h2, h3, cfg, uid);
    res.uid = uid;
    std::cout << uid << " [" << cfg.method << "] " << xlab << ": "
              << "f_diff = " << res.f[0] << " +- " << res.ferr[0] << ", "
              << "f_QCD = "  << res.f[1] << " +- " << res.ferr[1] << ", "
              << "f_gg = "   << res.f[2] << " +- " << res.ferr[2]
              << ", chi2/ndf = " << res.chi2 << "/" << res.ndf
              << (res.ok ? "" : "  (FIT PROBLEM)") << std::endl;

    // ------------------------------------------------------------------ //
    //  Canvas: self-normalized templates vs data
    //  (all unit area in the fit range, NOT scaled by the fitted fractions)
    // ------------------------------------------------------------------ //
    {
        TH1D *n_d = (TH1D *) hd->Clone("norm_data_"+uid);
        TH1D *n_t[3] = {(TH1D *) h1->Clone("norm_diff_"+uid),
                        (TH1D *) h2->Clone("norm_qcd_"+uid),
                        (TH1D *) h3->Clone("norm_gg_"+uid)};
        int tcolors[3] = {cmsBlue, cmsRed, kOrange+1};

        double nmax = n_d->GetMaximum();
        for (int t=0; t<3; t++) nmax = std::max(nmax, n_t[t]->GetMaximum());

        n_d->GetYaxis()->SetRange(0, 0);
        n_d->SetMinimum(0.);
        n_d->SetMaximum(1.7 * nmax);
        n_d->GetXaxis()->SetTitle(xlab);
        n_d->GetYaxis()->SetTitle("Normalized entries per event");
        n_d->SetLineColor(kBlack);
        n_d->SetMarkerColor(kBlack);
        n_d->SetMarkerStyle(kFullCircle);

        TLegend *leg_n = new TLegend(0.55, 0.5, 0.93, 0.72);
        leg_n->AddEntry(n_d, "Data", "pe");
        for (int t=0; t<3; t++) {
            n_t[t]->GetYaxis()->SetRange(0, 0);
            n_t[t]->SetLineColor(tcolors[t]);
            n_t[t]->SetMarkerColor(tcolors[t]);
            n_t[t]->SetLineWidth(2);
            leg_n->AddEntry(n_t[t], tmpl_name[t], "l");
        }

        TCanvas *c_n = new TCanvas("c_templates_"+uid, "templates "+uid, 800, 700);
        c_n->SetTopMargin(0.1);
        c_n->SetBottomMargin(0.15);
        c_n->SetLeftMargin(0.15);
        c_n->SetRightMargin(0.05);

        n_d->Draw("pe");
        for (int t=0; t<3; t++) n_t[t]->Draw("hist same");
        n_d->Draw("pe same");
        leg_n->Draw();
        if (isData) draw_header();
        else        draw_header_simulation();

        TLatex *sel_n = new TLatex();
        sel_n->SetNDC();
        sel_n->SetTextAlign(11);
        sel_n->SetTextSize(20);
        sel_n->DrawLatex(0.2, 0.8, "Events with AK4 dijets, p_{T,1} > 30 GeV, p_{T,2} > 20 GeV");
        if (useYRange) sel_n->DrawLatex(0.2, 0.76, Form("%.1f < y_{jj} < %.1f", yMin, yMax));
        else           sel_n->DrawLatex(0.2, 0.76, "all y_{jj}");
        double ytxt_n = 0.72;
        if (useZCut) {
            sel_n->DrawLatex(0.2, ytxt_n, Form("%s #geq %g", zlab.Data(), zMin));
            ytxt_n -= 0.04;
        }
        sel_n->DrawLatex(0.2, ytxt_n - 0.02, Form("Unit area in %.1f < %s < %.1f", cfg.xmin, "#Delta#eta", cfg.xmax));

        c_n->Print("plots/rapidity_gap/"+outtag+"_templates_"+hname+cuttag+"_full.pdf");
    }

    // fitted components
    TH1D *c1 = (TH1D *) h1->Clone("fitc1_"+uid);
    c1->Scale(res.f[0]);
    TH1D *c2 = (TH1D *) h2->Clone("fitc2_"+uid);
    c2->Scale(res.f[1]);
    TH1D *c3 = (TH1D *) h3->Clone("fitc3_"+uid);
    c3->Scale(res.f[2]);
    TH1D *csum = (TH1D *) c1->Clone("fitsum_"+uid);
    csum->Add(c2);
    csum->Add(c3);

    // 1.7: leave room for the text
    double hmax = std::max({hd->GetMaximum(), csum->GetMaximum(), c1->GetMaximum(), c2->GetMaximum(), c3->GetMaximum()});
    hd->GetYaxis()->SetRangeUser(0., 1.7*hmax);
    hd->GetXaxis()->SetTitle(xlab);

    hd->SetLineColor(kBlack);
    hd->SetMarkerColor(kBlack);
    hd->SetMarkerStyle(kFullCircle);

    c1->SetLineColor(cmsBlue);
    c1->SetLineStyle(kDashed);
    c1->SetLineWidth(2);
    c2->SetLineColor(cmsRed);
    c2->SetLineStyle(kDashed);
    c2->SetLineWidth(2);
    c3->SetLineColor(kOrange+1);
    c3->SetLineStyle(kDashed);
    c3->SetLineWidth(2);
    csum->SetLineColor(kGreen+2);
    csum->SetLineWidth(2);

    TLegend *leg = new TLegend(0.55, 0.42, 0.93, 0.72);
    leg->AddEntry(hd, "Data", "pe");
    leg->AddEntry(csum, "Template fit", "l");
    leg->AddEntry(c1, Form("%s (%s)", tmpl_name[0], frac_label[0]), "l");
    leg->AddEntry(c2, Form("%s (%s)", tmpl_name[1], frac_label[1]), "l");
    leg->AddEntry(c3, Form("%s (%s)", tmpl_name[2], frac_label[2]), "l");

    // Draw
    TCanvas *c = new TCanvas("c_fit_"+uid, uid, 800, 700);
    c->SetTopMargin(0.1);
    c->SetBottomMargin(0.15);
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.05);

    hd->Draw("pe");
    c1->Draw("hist same");
    c2->Draw("hist same");
    c3->Draw("hist same");
    csum->Draw("hist same");
    hd->Draw("pe same");
    leg->Draw();
    if (isData) draw_header();
    else        draw_header_simulation();

    // event selection
    TLatex *sel = new TLatex();
    sel->SetNDC();
    sel->SetTextAlign(11);
    sel->SetTextSize(20);
    sel->DrawLatex(0.2, 0.8, "Events with AK4 dijets, p_{T,1} > 30 GeV, p_{T,2} > 20 GeV");
    if (useYRange) sel->DrawLatex(0.2, 0.76, Form("%.1f < y_{jj} < %.1f", yMin, yMax));
    else           sel->DrawLatex(0.2, 0.76, "all y_{jj}");
    double ytxt = 0.72;
    if (useZCut) {
        sel->DrawLatex(0.2, ytxt, Form("%s #geq %g", zlab.Data(), zMin));
        ytxt -= 0.04;
    }

    // fit result (below the legend's left edge, so it stays readable)
    TString method = (cfg.method == "roofit") ? "RooFit (Minuit)" : "#chi^{2} grid";
    sel->DrawLatex(0.2, ytxt - 0.02, method);
    for (int t=0; t<3; t++)
        sel->DrawLatex(0.2, ytxt - 0.06 - 0.04*t, Form("%s = %.3f #pm %.3f", frac_label[t], res.f[t], res.ferr[t]));
    sel->DrawLatex(0.2, ytxt - 0.18, Form("#chi^{2}/ndf = %.1f/%d", res.chi2, res.ndf));

    c->Print("plots/rapidity_gap/"+outtag+"_"+hname+cuttag+"_"+cfg.method+"_full.pdf");
    return res;
}

// ------------------------------------------------------------------ //
//
//  One canvas per fit with the chi2 scan:
//    left pad  : #Delta#chi^{2} = chi2 - chi2_min over (f_diff, f_QCD)
//                (f_gg = 1 - f_diff - f_QCD, so the allowed region is the
//                triangle f_diff + f_QCD <= 1); star = best fit
//    right pad : profiled #Delta#chi^{2} vs each fraction (minimum over the
//                other two); dashed line = #Delta#chi^{2} = 1
//
// ------------------------------------------------------------------ //
void draw_chi2_canvas(const std::vector<FitResult> &results, const std::vector<TString> &labels,
                      const FitConfig &cfg, TString outtag, bool isData)
{
    int n_fits = results.size();
    int colors[3] = {cmsBlue, cmsRed, kOrange+1};

    for (int ifit=0; ifit<n_fits; ifit++) {
        const FitResult &r = results[ifit];
        if (!r.hchi2 || !r.gprof[0]) continue;

        double chi2min = TMath::MinElement(r.gprof[0]->GetN(), r.gprof[0]->GetY());

        TCanvas *c = new TCanvas("c_chi2_"+r.uid, "chi2 scan "+r.uid, 1600, 700);
        c->Divide(2, 1);

        // ---- left: 2D map ----
        c->cd(1);
        c->cd(1)->SetTopMargin(0.1);
        c->cd(1)->SetBottomMargin(0.15);
        c->cd(1)->SetLeftMargin(0.15);
        c->cd(1)->SetRightMargin(0.2);

        // bins outside the triangle are left at 0 (not drawn); valid bins get a tiny
        // offset so that the best-fit bin (#Delta#chi^{2} = 0) is drawn too
        TH2D *hdelta = (TH2D *) r.hchi2->Clone("hdelta_"+r.uid);
        int n = hdelta->GetNbinsX() - 1;
        for (int i=0; i<=n; i++) {
            for (int j=0; j<=n; j++) {
                if (i + j <= n) hdelta->SetBinContent(i+1, j+1, r.hchi2->GetBinContent(i+1, j+1) - chi2min + 1e-3);
                else            hdelta->SetBinContent(i+1, j+1, 0.);
            }
        }
        hdelta->SetTitle("");
        hdelta->SetMinimum(0.);
        hdelta->SetMaximum(20.);
        hdelta->GetXaxis()->SetRangeUser(0., 1.);
        hdelta->GetYaxis()->SetRangeUser(0., 1.);
        hdelta->GetXaxis()->SetTitle(frac_label[0]);
        hdelta->GetYaxis()->SetTitle(frac_label[1]);
        hdelta->GetZaxis()->SetTitle("#Delta#chi^{2}");
        hdelta->GetZaxis()->SetTitleOffset(1.4);
        hdelta->Draw("colz");

        TMarker *best = new TMarker(r.f[0], r.f[1], kFullStar);
        best->SetMarkerColor(cmsRed);
        best->SetMarkerSize(2.5);
        best->Draw();

        if (isData) draw_header();
        else        draw_header_simulation();

        TLatex *txt = new TLatex();
        txt->SetNDC();
        txt->SetTextAlign(11);
        txt->SetTextSize(20);
        txt->DrawLatex(0.6, 0.82, labels[ifit]);

        // ---- right: profiled chi2 for each fraction ----
        c->cd(2);
        c->cd(2)->SetTopMargin(0.1);
        c->cd(2)->SetBottomMargin(0.15);
        c->cd(2)->SetLeftMargin(0.15);
        c->cd(2)->SetRightMargin(0.05);

        TLegend *leg = new TLegend(0.55, 0.62, 0.93, 0.82);
        for (int t=0; t<3; t++) {
            TGraph *g = (TGraph *) r.gprof[t]->Clone(Form("gdelta%d_", t)+r.uid);
            for (int p=0; p<g->GetN(); p++) g->GetY()[p] -= chi2min;

            g->SetTitle("");
            g->SetMinimum(0.);
            g->SetMaximum(10.);
            g->GetXaxis()->SetLimits(0., 1.);
            g->GetXaxis()->SetTitle("Fraction");
            g->GetYaxis()->SetTitle("Profiled #Delta#chi^{2}");
            g->SetLineColor(colors[t]);
            g->SetLineWidth(2);
            g->Draw(t == 0 ? "AL" : "L same");

            leg->AddEntry(g, Form("%s = %.3f #pm %.3f", frac_label[t], r.f[t], r.ferr[t]), "l");
        }
        TLine *l_one = new TLine(0., 1., 1., 1.);
        l_one->SetLineStyle(kDashed);
        l_one->Draw();
        leg->Draw();

        if (isData) draw_header();
        else        draw_header_simulation();

        TLatex *txt2 = new TLatex();
        txt2->SetNDC();
        txt2->SetTextAlign(11);
        txt2->SetTextSize(20);
        txt2->DrawLatex(0.2, 0.82, labels[ifit]);
        txt2->DrawLatex(0.2, 0.77, Form("#chi^{2}/ndf = %.1f/%d", r.chi2, r.ndf));

        c->Print("plots/rapidity_gap/"+outtag+"_chi2_"+r.uid+"_"+cfg.method+"_full.pdf");
    }
}

// useYRange = false -> integrate over the full dijet y range
// useYRange = true  -> integrate over yMin < y < yMax
// detaMin           -> minimum larger gap for the additional canvases with a cut
// fitMethod         -> "grid" (custom chi2 scan) or "roofit" (RooFit + Minuit)
void do_rapidity_gap_full_template_fit(bool useYRange = true, double yMin = -1., double yMax = 1.,
                                       double detaMin = 2.,
                                       TString fitMethod = "grid",
                                       double fitXmin = 0.2, double fitXmax = 3.5)
{
    gStyle->SetOptStat(0);
    gStyle->SetPalette(kViridis);
    gStyle->SetLegendTextSize(24);
    gStyle->SetLabelSize(24, "XYZ");
    gStyle->SetTitleSize(28, "XYZ");

    if (fitMethod != "grid" && fitMethod != "roofit") {
        std::cout << "ERROR: fitMethod must be \"grid\" or \"roofit\"" << std::endl;
        return;
    }

    FitConfig cfg;
    cfg.method = fitMethod;
    cfg.xmin = fitXmin;
    cfg.xmax = fitXmax;
    // cfg.nsteps = 200;              // grid resolution in the fractions
    // cfg.useTemplateErrors = true;  // grid: include MC template stat. errors

    TString suffix_data = "_0nXnOneSided_noRG_jteta1p0";
    TString suffix_mc = "_noRG_jteta1p0";
    TString outtag = "templatefit"; // used in the output file names

    TString sample_data = "hiforwardAll_2024rereco";
    TString sample_diff = "beamA_diffraction_pthat10";
    TString sample_qcd  = "beamA_qcd_pthat10";
    TString sample_gg   = "gmgm2qqbar_pthat10";

    TFile *f_data = new TFile("histos/"+sample_data+"_rapidity_gap_full"+suffix_data+".root"); // requires plot_rapgap_noise.C
    TFile *f_diff = new TFile("histos/"+sample_diff+"_rapidity_gap_full"+suffix_mc+".root");
    TFile *f_qcd  = new TFile("histos/"+sample_qcd+"_rapidity_gap_full"+suffix_mc+".root");
    TFile *f_gg   = new TFile("histos/"+sample_gg+"_rapidity_gap_full"+suffix_mc+".root");

    bool isData = sample_data.Contains("hiforward");

    std::vector<FitResult> results;
    std::vector<TString> labels; // for the chi2 canvas

    // smaller gap (<), integrated over the larger gap (>)
    results.push_back(draw_template_fit_canvas(f_data, f_diff, f_qcd, f_gg,
                             "h_y_vs_rapgap_sl", "#Delta#eta^{<}", "#Delta#eta^{>}",
                             outtag, isData, cfg, useYRange, yMin, yMax));
    labels.push_back("#Delta#eta^{<}");

    // second candidate smaller gap (<), integrated over the larger gap (>)
    results.push_back(draw_template_fit_canvas(f_data, f_diff, f_qcd, f_gg,
                             "h_y_vs_rapgap2_sl", "#Delta#eta^{<}_{2}", "#Delta#eta^{>}_{2}",
                             outtag, isData, cfg, useYRange, yMin, yMax));
    labels.push_back("#Delta#eta^{<}_{2}");

    // same two, but requiring the larger gap (z axis) >= detaMin before projecting
    results.push_back(draw_template_fit_canvas(f_data, f_diff, f_qcd, f_gg,
                             "h_y_vs_rapgap_sl", "#Delta#eta^{<}", "#Delta#eta^{>}",
                             outtag, isData, cfg, useYRange, yMin, yMax, detaMin));
    labels.push_back(Form("#Delta#eta^{<}, #Delta#eta^{>} #geq %g", detaMin));

    results.push_back(draw_template_fit_canvas(f_data, f_diff, f_qcd, f_gg,
                             "h_y_vs_rapgap2_sl", "#Delta#eta^{<}_{2}", "#Delta#eta^{>}_{2}",
                             outtag, isData, cfg, useYRange, yMin, yMax, detaMin));
    labels.push_back(Form("#Delta#eta^{<}_{2}, #Delta#eta^{>}_{2} #geq %g", detaMin));

    // chi2 scans for all the fits
    draw_chi2_canvas(results, labels, cfg, outtag, isData);
}