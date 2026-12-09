#include "../../cms_palette.h"
#include "../common/utils.h"

SetGlobalStyle();

// ---------------------------------------------------------------------------
// Configuration shared by all samples
// ---------------------------------------------------------------------------

// Suffixes of the input files (reco and gen can differ)
const TString kSuffixReco = "_noRG_noDijet_pt1p0";
// const TString kSuffixReco = "";
const TString kSuffixGen  = "_noRG_noDijet_pt0p5";

// Extra tag for the output files, e.g. "_noRG_noDijet"
const TString kOutTag = "";

// One entry per sample: reco and gen files share the same name stem
struct Sample {
    TString name;       // file name stem (without suffix)
    TString label;      // sample label written on the canvas
    int     color;      // color of the gen distributions
    int     marker;     // gen full marker (without thresholds)
    int     markerOpen; // gen open marker (with thresholds)
    bool    draw;       // set to false to skip the sample
    TFile  *fileReco;   // filled by openSamples()
    TFile  *fileGen;    // filled by openSamples()
};

// Reco style (same for all samples)
const int kRecoColor      = kBlack;
const int kRecoMarker     = kFullCircle;
const int kRecoMarkerOpen = kOpenCircle;

// ---------------------------------------------------------------------------
// Configuration: edit this to add / remove / hide samples (MC only)
// ---------------------------------------------------------------------------
std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;
    //          name                          legend label    color          full marker          open marker          draw
    // s.push_back({"beamA_diffraction_pthat10", "Diffraction",  cmsBlue,       kFullTriangleUp,     kOpenTriangleUp,     false, nullptr, nullptr});
    s.push_back({"beamA_qcd_pthat10",         "QCD",          cmsRed,        kFullTriangleDown,   kOpenTriangleDown,   true,  nullptr, nullptr});
    // s.push_back({"gmgm2qqbar_pthat10",        "#gamma#gamma", cmsLightOlive, kFullSquare,         kOpenSquare,         false, nullptr, nullptr});
    return s;
}

// Open one input file; returns nullptr on failure
TFile *openFile(TString fin)
{
    TFile *f = new TFile(fin);
    if (!f || f->IsZombie()) {
        std::cout << "ERROR: could not open file " << fin << std::endl;
        return nullptr;
    }
    std::cout << "Loaded file " << fin << std::endl;
    return f;
}

// Open reco and gen files of every drawn sample; keeps samples that have both
std::vector<Sample *> openSamples(std::vector<Sample> &samples)
{
    std::vector<Sample *> active;
    for (auto &s : samples) {
        if (!s.draw) continue;
        s.fileReco = openFile("histos/"+s.name+"_rapidity_gap_full"+kSuffixReco+".root");
        s.fileGen  = openFile("histos/"+s.name+"_gen_particles"+kSuffixGen+".root");
        if (!s.fileReco || !s.fileGen) continue;
        active.push_back(&s);
    }
    return active;
}

// ------------------------------------------------------------------ //
//
//  Get a 1D projection of a TH3F (proj = "x", "y" or "z").
//  "tag" keeps the reco and gen histogram names unique.
//
// ------------------------------------------------------------------ //
TH1 *get_pf_projection(TFile *file, TString hname, TString proj,
                       TString tag, TString xlab)
{
    TH3F *h3 = (TH3F *) file->Get(hname);
    if (!h3) {
        std::cout << "ERROR: could not find " << hname << " in " << file->GetName() << std::endl;
        return nullptr;
    }

    TH1 *h = (TH1 *) h3->Project3D(proj); // 1D projections are TH1D
    h->SetName(hname+"_proj"+proj+"_"+tag);
    h->SetDirectory(0);
    h->SetTitle("");
    h->GetXaxis()->SetTitle(xlab);
    return h;
}

// ------------------------------------------------------------------ //
//
//  One canvas for one variable and one sample, with 4 distributions:
//  reco and gen, each without and with thresholds.
//
//  hname     : TH3F without thresholds
//  hname_thr : TH3F with thresholds
//  proj      : "x", "y" or "z"
//  normalize : reco and gen are each divided by their own integral
//              WITHOUT thresholds, so the threshold loss stays visible
//
// ------------------------------------------------------------------ //
void draw_reco_gen_canvas(const Sample &s,
                          TString hname, TString hname_thr,
                          TString proj, TString xlab,
                          TString varname, TString title,
                          bool normalize, bool logy,
                          bool useXRange = false, double xMin = 0., double xMax = 0.)
{
    const TString tag = varname+"_"+s.name;

    // order: reco, reco thr, gen, gen thr
    std::vector<TH1 *> h = {
        get_pf_projection(s.fileReco, hname,     proj, "reco_"+tag,     xlab),
        get_pf_projection(s.fileReco, hname_thr, proj, "reco_thr_"+tag, xlab),
        get_pf_projection(s.fileGen,  hname,     proj, "gen_"+tag,      xlab),
        get_pf_projection(s.fileGen,  hname_thr, proj, "gen_thr_"+tag,  xlab)
    };
    for (auto hh : h) if (!hh) return;

    const int colors[]  = {kRecoColor,  kRecoColor,      s.color,  s.color};
    const int markers[] = {kRecoMarker, kRecoMarkerOpen, s.marker, s.markerOpen};
    const char *labels[] = {"Reco, no thresholds", "Reco, E > E_{th}",
                            "Gen, no thresholds",  "Gen, E > E_{th}"};

    // integrals are taken before any scaling
    const double normReco = h[0]->Integral();
    const double normGen  = h[2]->Integral();

    double hmax = 0.;
    double hmin = 1e300; // smallest positive content, for the log scale
    for (int i=0; i<4; i++) {
        const double norm = i < 2 ? normReco : normGen;
        if (normalize && norm > 0.) h[i]->Scale(1. / norm);

        h[i]->SetLineColor(colors[i]);
        h[i]->SetMarkerColor(colors[i]);
        h[i]->SetMarkerStyle(markers[i]);
        h[i]->GetYaxis()->SetTitle(normalize ? "Normalized entries" : "Entries");
        if (useXRange) h[i]->GetXaxis()->SetRangeUser(xMin, xMax);

        hmax = std::max(hmax, h[i]->GetMaximum());
        for (int b=1; b<=h[i]->GetNbinsX(); b++) {
            double v = h[i]->GetBinContent(b);
            if (v > 0.) hmin = std::min(hmin, v);
        }
    }
    if (hmin > hmax) hmin = 1e-6 * hmax; // all-empty safeguard

    TLegend *leg = new TLegend(0.58, 0.66, 0.92, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(20);

    TCanvas *c = new TCanvas("c_recogen_"+tag, title+" "+varname, 800, 700);
    formatCanvas1D(c);
    if (logy) c->SetLogy();

    for (int i=0; i<4; i++) {
        if (logy) h[i]->GetYaxis()->SetRangeUser(0.3*hmin, 100.*hmax);
        else      h[i]->GetYaxis()->SetRangeUser(0., 1.6*hmax);
        h[i]->Draw(i == 0 ? "pe" : "pe same");
        leg->AddEntry(h[i], labels[i], "pl");
    }
    leg->Draw();
    draw_header_simulation();

    TLatex *sel = new TLatex();
    sel->SetNDC();
    sel->SetTextAlign(11);
    sel->SetTextSize(20);
    sel->DrawLatex(0.2, 0.82, title);
    sel->DrawLatex(0.2, 0.78, s.label);

    c->Print("plots/pf_distributions/"+s.name+"_reco_vs_gen"+kOutTag+"_"+varname+".pdf");
}

// ------------------------------------------------------------------ //
//  Main
// ------------------------------------------------------------------ //
void draw_pf_distribution_reco_vs_gen(bool normalize = false)
{
    std::vector<Sample>   all     = makeSamples();
    std::vector<Sample *> samples = openSamples(all);

    // {histogram prefix, canvas title}
    const std::vector<std::pair<TString,TString>> species = {
        {"npf", "Neutral particles"},
        {"cpf", "Charged particles"},
        {"pf",  "All particles"}
    };

    for (auto s : samples) {
        for (const auto &sp : species) {
            const TString p     = sp.first;
            const TString title = sp.second;
            const TString h_E   = "h_"+p+"_E";
            const TString h_pt  = "h_"+p+"_pt";

            // E: Z projection of h_*_E
            draw_reco_gen_canvas(*s, h_E, h_E+"_Ethr", "z", "E [GeV]",
                                 p+"_E", title, normalize, true);

            // pt: Z projection of h_*_pt
            draw_reco_gen_canvas(*s, h_pt, h_pt+"_Ethr", "z", "p_{T} [GeV]",
                                 p+"_pt", title, normalize, true);

            // eta: X projection of h_*_E
            draw_reco_gen_canvas(*s, h_E, h_E+"_Ethr", "x", "#eta",
                                 p+"_eta", title, normalize, false);

            // phi: Y projection of h_*_E
            draw_reco_gen_canvas(*s, h_E, h_E+"_Ethr", "y", "#phi",
                                 p+"_phi", title, normalize, false);
        }
    }
}