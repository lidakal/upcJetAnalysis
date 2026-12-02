#include "../../cms_palette.h"

// ---------------------------------------------------------------------------
// Configuration shared by all samples
// ---------------------------------------------------------------------------

// Suffixes shared by groups of samples
const TString kSuffixMC   = "_noRG_noDijet";
const TString kSuffixData = "_0n0n_noRG_noDijet";

// Label for output file
// const TString outname = "beamA_diffraction_pthat10_noRG_noDijet";
const TString outname = "hiemptybx_2024rereco_noFilter";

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

    bool isData() const { return name.Contains("hiforward"); }
};

// ---------------------------------------------------------------------------
// Configuration: edit this to add / remove / hide samples
// ---------------------------------------------------------------------------
std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;
    //          name                              suffix        legend label   color          full marker          open marker          draw
    s.push_back({"hiforwardAll_2024rereco",       kSuffixData,  "0n0n Data",   kBlack,        kFullCircle,         kOpenCircle,         false, {}});
    s.push_back({"hiemptybx_2024rereco",          "_noFilter",   "EBX",         kBlack,        kFullCircle,         kOpenCircle,         true, {}});
    s.push_back({"beamA_diffraction_pthat10",     kSuffixMC,    "Diffraction", cmsBlue,       kFullTriangleUp,     kOpenTriangleUp,     false,  {}});
    s.push_back({"beamA_qcd_pthat10",             kSuffixMC,    "QCD",         cmsRed,        kFullTriangleDown,   kOpenTriangleDown,   false, {}});
    s.push_back({"gmgm2qqbar_pthat10",            kSuffixMC,    "#gamma#gamma",cmsLightOlive, kFullSquare,         kOpenSquare,         false, {}});
    return s;
}

// Open the input file of every drawn sample; returns pointers to the drawn ones
std::vector<Sample *> openSamples(std::vector<Sample> &samples)
{
    std::vector<Sample *> active;
    for (auto &s : samples) {
        if (!s.draw) continue;
        TString fin = "histos/"+s.name+"_rapidity_gap_full"+s.suffix+".root";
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
//  Get a 1D projection of a TH3F (proj = "x", "y" or "z").
//  Optionally normalized to unit integral.
//
// ------------------------------------------------------------------ //
TH1D *get_pf_projection(const Sample &s, TString hname, TString proj,
                        TString xlab, bool normalize)
{
    TH3F *h3 = (TH3F *) s.file->Get(hname);
    if (!h3) {
        std::cout << "ERROR: could not find " << hname << " in " << s.file->GetName() << std::endl;
        return nullptr;
    }

    TH1D *h = (TH1D *) h3->Project3D(proj);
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
    std::vector<TH1D *> h(ns, nullptr);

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
    sel->DrawLatex(0.2, 0.82, "Particle-flow candidates");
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
    TH1D *h     = get_pf_projection(s, hname,     proj, xlab, normalize);
    TH1D *h_thr = get_pf_projection(s, hname_thr, proj, xlab, normalize);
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
    sel->DrawLatex(0.2, 0.82, "Particle-flow candidates");
    sel->DrawLatex(0.2, 0.78, s.label);

    c->Print("plots/pf_distributions/"+outname+"_"+varname+"_thr_comparison.pdf");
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

    // histogram names, chosen by the boolean
    TString h_E  = useThr ? "h_pf_E_thr"  : "h_pf_E";
    TString h_pt = useThr ? "h_pf_pt_thr" : "h_pf_pt";

    // eta: X projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "x", "#eta",
                   useThr ? "pf_eta_thr" : "pf_eta", normalize, false);

    // phi: Y projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "y", "#phi",
                   useThr ? "pf_phi_thr" : "pf_phi", normalize, false);

    // E: Z projection of h_pf_E(_thr)
    draw_pf_canvas(samples, h_E, "z", "E [GeV]",
                   useThr ? "pf_E_thr" : "pf_E", normalize, true);

    // pt: Z projection of h_pf_pt(_thr)
    draw_pf_canvas(samples, h_pt, "z", "p_{T} [GeV]",
                   useThr ? "pf_pt_thr" : "pf_pt", normalize, true);

    // single sample: without vs. with thresholds on the same canvas
    if (compareThr && samples.size() == 1) {
        const Sample &s = *samples[0];

        draw_pf_thr_canvas(s, "h_pf_E",  "h_pf_E_thr",  "x", "#eta",
                           "pf_eta", normalize, false);

        draw_pf_thr_canvas(s, "h_pf_E",  "h_pf_E_thr",  "y", "#phi",
                           "pf_phi", normalize, false);

        draw_pf_thr_canvas(s, "h_pf_E",  "h_pf_E_thr",  "z", "E [GeV]",
                           "pf_E", normalize, true);

        draw_pf_thr_canvas(s, "h_pf_pt", "h_pf_pt_thr", "z", "p_{T} [GeV]",
                           "pf_pt", normalize, true);
    }
}