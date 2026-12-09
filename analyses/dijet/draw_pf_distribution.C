#include "../../cms_palette.h"
#include "../common/utils.h"

SetGlobalStyle();

// ---------------------------------------------------------------------------
// Configuration shared by all samples
// ---------------------------------------------------------------------------

// Suffixes shared by groups of samples
// const TString kSuffixMC   = "_noRG_noDijet_pt1p0";
const TString kSuffixMC   = "";
const TString kSuffixData = "_0n0n_noRG_noDijet";

// Label for output file
// const TString outname = "beamA_diffraction_pthat10_noRG_noDijet_pt1p0";
// const TString outname = "beamA_qcd_pthat10_noRG_noDijet_pt1p0";
// const TString outname = "hiemptybx_16Jan2024_noFilter_pt1p0";
const TString outname = "beamA_qcd_pthat10_noRG_gen_particles";

const bool isGen = true;

// One entry per sample: everything that depends on the sample lives here
struct Sample {
    TString name;       // file name stem (without suffix)
    TString suffix;     // suffix of the input file
    TString label;      // legend label
    int     color;
    int     marker;     // full marker (without thresholds)
    int     markerOpen; // open marker (with thresholds)
    bool    draw;       // set to false to hide the sample
    TFile  *file;       // filled by openSamples()

    bool isData() const { return (name.Contains("hiforward") || name.Contains("hiemptybx")); }
};

// ---------------------------------------------------------------------------
// Configuration: edit this to add / remove / hide samples
// ---------------------------------------------------------------------------
std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;
    //          name                              suffix        legend label   color          full marker          open marker          draw
    // s.push_back({"hiforwardAll_2024rereco",       kSuffixData,  "0n0n Data",   kBlack,        kFullCircle,         kOpenCircle,         false, {}});
    // s.push_back({"hiemptybx_16Jan2024",              "_noFilter_pt1p0",  "EBX",         kBlack,        kFullCircle,         kOpenCircle,         true, {}});
    // s.push_back({"beamA_diffraction_pthat10",     kSuffixMC,    "Diffraction", cmsBlue,       kFullTriangleUp,     kOpenTriangleUp,     false,  {}});
    s.push_back({"beamA_qcd_pthat10",             kSuffixMC,    "QCD",         cmsRed,        kFullTriangleDown,   kOpenTriangleDown,   true, {}});
    // s.push_back({"gmgm2qqbar_pthat10",            kSuffixMC,    "#gamma#gamma",cmsLightOlive, kFullSquare,         kOpenSquare,         false, {}});
    // s.push_back({"test_beamA_qcd_v3",                   "",           "QCD",         kBlack,        kFullCircle,         kOpenCircle,         true, {}});
    return s;
}

// Open the input file of every drawn sample; returns pointers to the drawn ones
std::vector<Sample *> openSamples(std::vector<Sample> &samples)
{
    std::vector<Sample *> active;
    for (auto &s : samples) {
        if (!s.draw) continue;
        TString fin = isGen ? "histos/"+s.name+"_gen_particles"+s.suffix+".root"
                            : "histos/"+s.name+"_rapidity_gap_full"+s.suffix+".root";
        s.file = new TFile(fin); // created by plot_rapidity_gap_full.C
        if (!s.file || s.file->IsZombie()) {
            std::cout << "ERROR: could not open file " << fin << std::endl;
            continue;
        } else {
            std::cout << "Loaded file " << fin << std::endl;
        }
        active.push_back(&s);
    }
    return active;
}

// ---------------------------------------------------------------------------
// Headers
// ---------------------------------------------------------------------------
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
    data->DrawLatex(0.95, 0.92, "2023 PbPb (5.36 TeV)");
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
    data->DrawLatex(0.95, 0.92, "PYTHIA8 (Pb-#gamma 5.36 TeV)");
}

// ------------------------------------------------------------------ //
//
//  Get a 1D projection of a TH3F (proj = "x", "y" or "z").
//  Optionally normalized to unit integral.
//
// ------------------------------------------------------------------ //
TH1F *get_pf_projection(const Sample &s, TString hname, TString proj,
                        TString xlab, bool normalize)
{
    TH3F *h3 = (TH3F *) s.file->Get(hname);
    if (!h3) {
        std::cout << "ERROR: could not find " << hname << " in " << s.file->GetName() << std::endl;
        return nullptr;
    }

    TH1F *h = (TH1F *) h3->Project3D(proj);
    h->SetName(hname+"_proj"+proj+"_"+s.name);
    h->SetDirectory(0);
    h->SetTitle("");

    if (normalize && h->Integral() > 0.) h->Scale(1. / h->Integral());

    h->GetXaxis()->SetTitle(xlab);
    h->GetYaxis()->SetTitle(normalize ? "Normalized entries" : "Entries");
    return h;
}

// ------------------------------------------------------------------ //
//
//  One canvas for one variable: the projection of one TH3F,
//  overlaid for all drawn samples.
//
//  hname     : TH3F to project (already chosen by the caller)
//  proj      : "x", "y" or "z"
//
// ------------------------------------------------------------------ //
void draw_pf_canvas(std::vector<Sample *> &samples,
                    TString hname, TString proj, TString xlab,
                    TString varname, bool normalize, bool logy,
                    bool useXRange = false, double xMin = 0., double xMax = 0.)
{
    int ns = samples.size();
    if (ns == 0) return;
    std::vector<TH1F *> h(ns, nullptr);

    bool isData = false;
    double hmax = 0.;
    double hmin = 1e300; // smallest positive content, for the log scale
    for (int i=0; i<ns; i++) {
        const Sample &s = *samples[i];
        if (s.isData()) isData = true;

        h[i] = get_pf_projection(s, hname, proj, xlab, normalize);
        if (!h[i]) return;

        h[i]->SetLineColor(s.color);
        h[i]->SetMarkerColor(s.color);
        h[i]->SetMarkerStyle(s.marker);
        if (useXRange) h[i]->GetXaxis()->SetRangeUser(xMin, xMax);

        hmax = std::max(hmax, h[i]->GetMaximum());
        for (int b=1; b<=h[i]->GetNbinsX(); b++) {
            double v = h[i]->GetBinContent(b);
            if (v > 0.) hmin = std::min(hmin, v);
        }
    }
    if (hmin > hmax) hmin = 1e-6 * hmax; // all-empty safeguard

    for (int i=0; i<ns; i++) {
        if (logy) h[i]->GetYaxis()->SetRangeUser(0.3*hmin, 30.*hmax);
        else      h[i]->GetYaxis()->SetRangeUser(0., 1.3*hmax);
    }

    TLegend *leg = new TLegend(0.6, 0.88-0.06*ns, 0.9, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for (int i=0; i<ns; i++) leg->AddEntry(h[i], samples[i]->label, "pl");

    // Draw
    TCanvas *c = new TCanvas("c_pf_"+varname+"_"+outname, varname, 800, 700);
    c->SetTopMargin(0.1);
    c->SetBottomMargin(0.15);
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.05);
    if (logy) c->SetLogy();

    for (int i=0; i<ns; i++) h[i]->Draw(i == 0 ? "pe" : "pe same");
    leg->Draw();
    if (isData) draw_header();
    else        draw_header_simulation();

    TLatex *sel = new TLatex();
    sel->SetNDC();
    sel->SetTextAlign(11);
    sel->SetTextSize(20);
    sel->DrawLatex(0.2, 0.82, isGen ? "Generated particles" : "Particle-flow candidates");
    sel->DrawLatex(0.2, 0.78, hname.Contains("_thr") ? "With thresholds" : "No thresholds");

    c->Print("plots/pf_distributions/"+outname+"_"+varname+".pdf");
}

// ------------------------------------------------------------------ //
//
//  One canvas for one variable and ONE sample: the projection without
//  thresholds (full marker) and with thresholds (open marker) overlaid.
//
//  hname     : TH3F without thresholds
//  hname_thr : TH3F with thresholds
//  proj      : "x", "y" or "z"
//
// ------------------------------------------------------------------ //
void draw_pf_thr_canvas(const Sample &s,
                        TString hname, TString hname_thr,
                        TString proj, TString xlab,
                        TString varname, bool normalize, bool logy,
                        bool useXRange = false, double xMin = 0., double xMax = 0.)
{
    TH1F *h     = get_pf_projection(s, hname,     proj, xlab, normalize);
    TH1F *h_thr = get_pf_projection(s, hname_thr, proj, xlab, normalize);
    if (!h || !h_thr) return;

    // same color, full marker without thresholds, open marker with thresholds
    h->SetLineColor(s.color);
    h->SetMarkerColor(s.color);
    h->SetMarkerStyle(s.marker);

    h_thr->SetLineColor(s.color);
    h_thr->SetMarkerColor(s.color);
    h_thr->SetMarkerStyle(s.markerOpen);

    double hmax = 0.;
    double hmin = 1e300; // smallest positive content, for the log scale
    for (auto hh : {h, h_thr}) {
        if (useXRange) hh->GetXaxis()->SetRangeUser(xMin, xMax);
        hmax = std::max(hmax, hh->GetMaximum());
        for (int b=1; b<=hh->GetNbinsX(); b++) {
            double v = hh->GetBinContent(b);
            if (v > 0.) hmin = std::min(hmin, v);
        }
    }
    if (hmin > hmax) hmin = 1e-6 * hmax; // all-empty safeguard

    for (auto hh : {h, h_thr}) {
        if (logy) hh->GetYaxis()->SetRangeUser(0.3*hmin, 30.*hmax);
        else      hh->GetYaxis()->SetRangeUser(0., 1.3*hmax);
    }

    TLegend *leg = new TLegend(0.6, 0.76, 0.9, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->AddEntry(h,     "without thresholds", "pl");
    leg->AddEntry(h_thr, "E^{PF}>E_{th}",      "pl");

    // Draw
    TCanvas *c = new TCanvas("c_pf_thrcomp_"+varname+"_"+outname, varname+" thr comparison", 800, 700);
    c->SetTopMargin(0.1);
    c->SetBottomMargin(0.15);
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.05);
    if (logy) c->SetLogy();

    h->Draw("pe");
    h_thr->Draw("pe same");
    leg->Draw();
    if (s.isData()) draw_header();
    else            draw_header_simulation();

    TLatex *sel = new TLatex();
    sel->SetNDC();
    sel->SetTextAlign(11);
    sel->SetTextSize(20);
    sel->DrawLatex(0.2, 0.82, isGen ? "Generated particles" : "Particle-flow candidates");
    sel->DrawLatex(0.2, 0.78, s.label);

    c->Print("plots/pf_distributions/"+outname+"_"+varname+"_thr_comparison.pdf");
}

// ------------------------------------------------------------------ //
//  One canvas for ONE sample: projections of one TH3F on "proj",
//  overlaid for different cuts on another axis "cutAxis".
//  cuts are {low, high} pairs, snapped to the histogram bin edges.
// ------------------------------------------------------------------ //
void draw_pf_projections(const Sample &s, TString hname,
                         TString proj, TString xlab,
                         TString cutAxis, std::vector<std::pair<double,double>> cuts,
                         TString cutName, TString title,
                         TString varname, bool normalize, bool logy,
                         bool useXRange = false, double xMin = 0., double xMax = 0.)
{
    if (proj == cutAxis) {
        std::cout << "ERROR: projection and cut axis are both " << proj << std::endl;
        return;
    }
    TH3F *h3 = (TH3F *) s.file->Get(hname);
    if (!h3) {
        std::cout << "ERROR: could not find " << hname << std::endl;
        return;
    }

    // make projections with cuts
    TAxis *ax = cutAxis == "x" ? h3->GetXaxis()
              : cutAxis == "y" ? h3->GetYaxis() : h3->GetZaxis();

    const int colors[]  = {kBlack, cmsBlue, cmsViolet, cmsRed, cmsOrange, cmsYellow};
    const int markers[] = {kFullCircle, kFullSquare, kFullTriangleUp,
                           kFullTriangleDown, kFullDiamond, kFullCross};

    std::vector<TH1F *> h;
    std::vector<TString> labels;
    double hmax = 0., hmin = 1e300;

    for (auto &cut : cuts) {
        // skip empty ranges and ranges entirely outside the axis
        if (cut.second <= cut.first || cut.first >= ax->GetXmax() || cut.second <= ax->GetXmin()) {
            std::cout << "WARNING: skipping cut [" << cut.first << ", " << cut.second << "]" << std::endl;
            continue;
        }
        int first = ax->FindFixBin(cut.first);
        int last  = ax->FindFixBin(cut.second);
        if (ax->GetBinLowEdge(last) >= cut.second) last--; // upper edge is exclusive
        last = std::max(first, last);

        ax->SetRange(first, last);
        TH1F *hh = get_pf_projection(s, hname, proj, xlab, normalize);
        ax->SetRange(0, 0); // reset, the TH3F is reused by other plots
        if (!hh) return;

        int i = h.size();
        hh->SetName(TString::Format("%s_%s_cut%s%d", hname.Data(), proj.Data(), cutAxis.Data(), i));
        hh->SetLineColor(colors[i % 6]);
        hh->SetMarkerColor(colors[i % 6]);
        hh->SetMarkerStyle(markers[i % 6]);
        if (useXRange) hh->GetXaxis()->SetRangeUser(xMin, xMax);

        // label with the bin edges actually used
        double lo = ax->GetBinLowEdge(first), up = ax->GetBinUpEdge(last);
        if      (last > ax->GetNbins()) labels.push_back(TString::Format("%s > %g", cutName.Data(), lo));
        else if (first < 1)             labels.push_back(TString::Format("%s < %g", cutName.Data(), up));
        else labels.push_back(TString::Format("%g < %s < %g", lo, cutName.Data(), up));

        hmax = std::max(hmax, hh->GetMaximum());
        for (int b=1; b<=hh->GetNbinsX(); b++) {
            double v = hh->GetBinContent(b);
            if (v > 0.) hmin = std::min(hmin, v);
        }
        h.push_back(hh);
    }
    if (h.empty()) return;
    if (hmin > hmax) hmin = 1e-6 * hmax;

    TCanvas *c = new TCanvas("c_pf_proj_"+varname+"_"+outname, title, 800, 700);
    c->SetTopMargin(0.1);
    c->SetBottomMargin(0.15);
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.05);
    if (logy) c->SetLogy();

    TLegend *leg = new TLegend(0.58, 0.88-0.05*h.size(), 0.92, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(20);


    for (size_t i=0; i<h.size(); i++) {
        if (logy) h[i]->GetYaxis()->SetRangeUser(0.3*hmin, 100.*hmax);
        else      h[i]->GetYaxis()->SetRangeUser(0., 1.6*hmax);
        h[i]->Draw(i == 0 ? "pe" : "pe same");
        leg->AddEntry(h[i], labels[i], "pl");
    }
    leg->Draw();
    if (s.isData()) draw_header();
    else            draw_header_simulation();

    TLatex *sel = new TLatex();
    sel->SetNDC();
    sel->SetTextAlign(11);
    sel->SetTextSize(20);
    sel->DrawLatex(0.2, 0.82, title);
    sel->DrawLatex(0.2, 0.78, s.label);

    c->Print("plots/pf_distributions/"+outname+"_"+varname+"_projections.pdf");
}

// compareThr -> if there is exactly one drawn sample, also make one canvas per
//               variable overlaying the distributions without / with thresholds
void draw_pf_distribution(bool useThr = false, bool normalize = false, bool compareThr = true)
{
    gStyle->SetOptStat(0);
    gStyle->SetPalette(kViridis);
    gStyle->SetLegendTextSize(24);
    gStyle->SetLabelSize(24, "XYZ");
    gStyle->SetTitleSize(28, "XYZ");

    std::vector<Sample>   all     = makeSamples();
    std::vector<Sample *> samples = openSamples(all);

    // All PF
    // histogram names, chosen by the boolean
    TString h_E  = useThr ? "h_pf_E_Ethr"  : "h_pf_E";
    TString h_pt = useThr ? "h_pf_pt_Ethr" : "h_pf_pt";

    // eta: X projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "x", "#eta",
                   useThr ? "pf_eta_Ethr" : "pf_eta", normalize, false);

    // phi: Y projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "y", "#phi",
                   useThr ? "pf_phi_Ethr" : "pf_phi", normalize, false);

    // E: Z projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "z", "E [GeV]",
                   useThr ? "pf_E_Ethr" : "pf_E", normalize, true);

    // pt: Z projection of h_pf_pt(_thr)
    draw_pf_canvas(samples, h_pt, "z", "p_{T} [GeV]",
                   useThr ? "pf_pt_Ethr" : "pf_pt", normalize, true);

    // Neutral PF
    // histogram names, chosen by the boolean
    h_E  = useThr ? "h_npf_E_Ethr"  : "h_npf_E";
    h_pt = useThr ? "h_npf_pt_Ethr" : "h_npf_pt";

    // eta: X projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "x", "#eta",
                   useThr ? "npf_eta_Ethr" : "npf_eta", normalize, false);

    // phi: Y projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "y", "#phi",
                   useThr ? "npf_phi_Ethr" : "npf_phi", normalize, false);

    // E: Z projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "z", "E [GeV]",
                   useThr ? "npf_E_Ethr" : "npf_E", normalize, true);

    // pt: Z projection of h_pf_pt(_thr)
    draw_pf_canvas(samples, h_pt, "z", "p_{T} [GeV]",
                   useThr ? "npf_pt_Ethr" : "npf_pt", normalize, true);

    // Charged PF
    // histogram names, chosen by the boolean
    h_E  = useThr ? "h_cpf_E_Ethr"  : "h_cpf_E";
    h_pt = useThr ? "h_cpf_pt_Ethr" : "h_cpf_pt";

    // eta: X projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "x", "#eta",
                   useThr ? "cpf_eta_Ethr" : "cpf_eta", normalize, false);

    // phi: Y projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "y", "#phi",
                   useThr ? "cpf_phi_Ethr" : "cpf_phi", normalize, false);

    // E: Z projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "z", "E [GeV]",
                   useThr ? "cpf_E_Ethr" : "cpf_E", normalize, true);

    // pt: Z projection of h_pf_pt(_thr)
    draw_pf_canvas(samples, h_pt, "z", "p_{T} [GeV]",
                   useThr ? "cpf_pt_Ethr" : "cpf_pt", normalize, true);

    // single sample: without vs. with thresholds on the same canvas
    if (compareThr && samples.size() == 1) {
        const Sample &s = *samples[0];

        draw_pf_thr_canvas(s, "h_pf_E",  "h_pf_E_Ethr",  "x", "#eta",
                           "pf_eta", normalize, false);

        draw_pf_thr_canvas(s, "h_pf_E",  "h_pf_E_Ethr",  "y", "#phi",
                           "pf_phi", normalize, false);

        draw_pf_thr_canvas(s, "h_pf_E",  "h_pf_E_Ethr",  "z", "E [GeV]",
                           "pf_E", normalize, true);

        draw_pf_thr_canvas(s, "h_pf_pt", "h_pf_pt_Ethr", "z", "p_{T} [GeV]",
                           "pf_pt", normalize, true);

        draw_pf_thr_canvas(s, "h_npf_E",  "h_npf_E_Ethr",  "x", "#eta",
                           "npf_eta", normalize, false);

        draw_pf_thr_canvas(s, "h_npf_E",  "h_npf_E_Ethr",  "y", "#phi",
                           "npf_phi", normalize, false);

        draw_pf_thr_canvas(s, "h_npf_E",  "h_npf_E_Ethr",  "z", "E [GeV]",
                           "npf_E", normalize, true);

        draw_pf_thr_canvas(s, "h_npf_pt", "h_npf_pt_Ethr", "z", "p_{T} [GeV]",
                           "npf_pt", normalize, true);

        draw_pf_thr_canvas(s, "h_cpf_E",  "h_cpf_E_Ethr",  "x", "#eta",
                           "cpf_eta", normalize, false);

        draw_pf_thr_canvas(s, "h_cpf_E",  "h_cpf_E_Ethr",  "y", "#phi",
                           "cpf_phi", normalize, false);

        draw_pf_thr_canvas(s, "h_cpf_E",  "h_cpf_E_Ethr",  "z", "E [GeV]",
                           "cpf_E", normalize, true);

        draw_pf_thr_canvas(s, "h_cpf_pt", "h_cpf_pt_Ethr", "z", "p_{T} [GeV]",
                           "cpf_pt", normalize, true);
    }

    if (samples.size() == 1) {
        draw_pf_projections(*samples[0], "h_npf_pt",
                            "x", "#eta",
                            "z", {{0., 1e9}, {0., 0.5}, {0.5, 3.}, {3., 5.}, {5., 10.}, {1., 1e9}},
                            "p_{T}", isGen ? "Generated neutral particles" : "Neutral particle-flow candidates",
                            "npf_eta_ptcuts", false, false);

        draw_pf_projections(*samples[0], "h_npf_E",
                            "x", "#eta",
                            "z", {{0., 1e9}, {0., 0.5}, {0.5, 3.}, {3., 5.}, {5., 7.}, {7., 10.}},
                            "E", isGen ? "Generated neutral particles" : "Neutral particle-flow candidates",
                            "npf_eta_Ecuts", true, false);

        draw_pf_projections(*samples[0], "h_cpf_pt",
                            "x", "#eta",
                            "z", {{0., 1e9}, {0., 0.5}, {0.5, 3.}, {3., 5.}, {5., 10.}, {1., 1e9}},
                            "p_{T}", isGen ? "Generated charged particles" : "Charged particle-flow candidates",
                            "cpf_eta_ptcuts", false, false);

        draw_pf_projections(*samples[0], "h_cpf_E",
                            "x", "#eta",
                            "z", {{0., 1e9}, {0., 0.5}, {0.5, 3.}, {3., 5.}, {5., 10.}, {1., 1e9}},
                            "E", isGen ? "Generated charged particles" : "Charged particle-flow candidates",
                            "cpf_eta_Ecuts", false, false);
    }
}