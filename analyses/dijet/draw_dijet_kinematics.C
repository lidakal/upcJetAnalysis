#include "../../cms_palette.h"
#include <map>
#include <vector>

// ---------------------------------------------------------------------------
// One entry per MC sample. To add a sample, add ONE line in makeSamples().
// ---------------------------------------------------------------------------
struct Sample {
    TString name;        // base name of the file (also used to make unique histogram names)
    TString suffix;      // file suffix, e.g. "_oppHF"; file is histos/<name>_dijet_kinematics<suffix>.root
    TString label;       // legend label
    Int_t color;
    Style_t fullMarker;  // used for QT, Minv, y, PHI, <cos>
    Style_t openMarker;  // used for PT (overlaid on the QT plot)
    bool    draw;        // false = loaded but not drawn (like the old commented-out beamB)
    std::map<TString, TH1*> h;
};

// 1D histograms normalized to unit area (after rebinning by 2)
const std::vector<TString> kKeys1D     = {"h_QT", "h_PT", "h_Minv", "h_y"};
// dN/dPHI histogram, normalized (after rebinning by 5)
const std::vector<TString> kKeysPhi    = {"h_PHI_signed"};
// 2D histograms, only rebinned in X, then profiled
const std::vector<TString> kKeys2D     = {"h_cos2PHI_vs_QT", "h_cos4PHI_vs_QT"};

// Suffixes shared by groups of samples
const TString kSuffixMC   = "_oppHF";
const TString kSuffixData = "_0n0n_oppHF"; 

// Label for output file
const TString outname = "data_vs_MC";

// ---------------------------------------------------------------------------
// Configuration: edit this to add / remove / hide samples
// ---------------------------------------------------------------------------
std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;
    //          name                              suffix        legend label      color          full marker          open marker          draw
    s.push_back({"hiforwardAll_2024rereco",       kSuffixData,  "0n0n Data",      kBlack,        kFullCircle,         kOpenCircle,         true,  {}});
    s.push_back({"beamA_qcd_pthat10",             kSuffixMC,    "non-diffr.",     cmsViolet,     kFullDiamond,        kOpenDiamond,        true,  {}});
    s.push_back({"beamA_diffraction_pthat10",     kSuffixMC,    "diffr. (141X)",  cmsBlue,       kFullTriangleUp,     kOpenTriangleUp,     true,  {}});
    // s.push_back({"beamA_diffraction_pthat10_132X", kSuffixMC, "diffr. (132X)",  cmsRed,        kFullTriangleDown,   kOpenTriangleDown,   true,  {}});
    s.push_back({"beamA_diffractionSide2_pthat10",kSuffixMC,    "diffr. side 2",  cmsRed,        kFullSquare,         kOpenSquare,         true,  {}});
    s.push_back({"beamB_diffraction_pthat10",     kSuffixMC,    "BeamB, diffr.",  cmsLightBlue,  kFullTriangleDown,   kOpenTriangleDown,   false, {}});
    return s;
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
void loadSample(Sample &s)
{
    TString fname = "histos/" + s.name + "_dijet_kinematics" + s.suffix + ".root";
    TFile *f = TFile::Open(fname);
    if (!f || f->IsZombie()) {
        std::cerr << "ERROR: cannot open " << fname << std::endl;
        return;
    }
    std::cout << s.name << ": Loaded " << f->GetName() << std::endl;

    std::vector<TString> all;
    for (auto &k : kKeys1D)  all.push_back(k);
    for (auto &k : kKeysPhi) all.push_back(k);
    for (auto &k : kKeys2D)  all.push_back(k);

    for (auto &k : all) {
        TH1 *orig = (TH1*) f->Get(k);
        if (!orig) { std::cerr << "ERROR: " << k << " missing in " << fname << std::endl; continue; }
        TH1 *clone = (TH1*) orig->Clone(k + "_" + s.name);
        clone->SetDirectory(0);   // detach from the file so it can be closed
        s.h[k] = clone;
    }
    f->Close();
}

void preprocess(Sample &s)
{
    for (auto &k : kKeys1D) {
        TH1 *h = s.h[k];
        h->Rebin(2);
        h->Scale(1.0 / h->Integral(), "width");
    }
    for (auto &k : kKeysPhi) {
        TH1 *h = s.h[k];
        h->Rebin(5);
        h->Scale(1.0 / h->Integral(), "width");
    }
    // cos2PHI, cos4PHI: do not normalize, take profile
    for (auto &k : kKeys2D) {
        TH2 *h2 = (TH2*) s.h[k];
        h2->RebinX(5);
        TProfile *p = h2->ProfileX();
        s.h["p_" + k] = p;   // e.g. "p_h_cos2PHI_vs_QT"
    }
}

void style(Sample &s, TH1 *h, bool open = false)
{
    h->SetLineColor(s.color);
    h->SetMarkerColor(s.color);
    h->SetMarkerStyle(open ? s.openMarker : s.fullMarker);
}

// Overlay histogram `key` of every drawn sample.
// If !same, the first drawn histogram acts as the frame and gets axis titles / ranges.
// Pass xmin >= xmax or ymin >= ymax to skip setting that range.
void overlay(std::vector<Sample> &S, const TString &key, bool same,
             const TString &xTitle, const TString &yTitle,
             double xmin = 0, double xmax = 0, double ymin = 0, double ymax = 0,
             bool open = false)
{
    bool first = !same;
    for (auto &s : S) {
        if (!s.draw) continue;
        TH1 *h = s.h[key];
        style(s, h, open);
        if (first) {
            h->GetXaxis()->SetTitle(xTitle);
            h->GetYaxis()->SetTitle(yTitle);
            if (xmax > xmin) h->GetXaxis()->SetRangeUser(xmin, xmax);
            if (ymax > ymin) h->GetYaxis()->SetRangeUser(ymin, ymax);
            h->Draw();
            first = false;
        } else {
            h->Draw("same");
        }
    }
}

// Single-column legend with one entry per drawn sample
TLegend *makeLegend(std::vector<Sample> &S, const TString &key, bool open = false,
                    double x1 = 0.2, double x2 = 0.8, double ytop = 0.85)
{
    int n = 0;
    for (auto &s : S) if (s.draw) n++;
    TLegend *leg = new TLegend(x1, ytop - 0.05 * n, x2, ytop);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for (auto &s : S) if (s.draw) leg->AddEntry(s.h[key], s.label, "pl");
    return leg;
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------
void draw_dijet_kinematics()
{
    gStyle->SetPalette(kViridis);
    gStyle->SetTitleSize(32, "XYZ");
    gStyle->SetLabelSize(28, "XYZ");
    gStyle->SetLegendTextSize(28);

    std::vector<Sample> S = makeSamples();
    for (auto &s : S) { loadSample(s); preprocess(s); }

    // Reference sample used for legends (first drawn sample's histogram handles are per-sample)
    // ------------------------------------------------------------------
    // Canvas 1: QT + PT, Minv, y
    // ------------------------------------------------------------------
    TCanvas *c_kinematics = new TCanvas("c_kinematics", "c_kinematics", 2400, 800);
    c_kinematics->Divide(3, 1);

    c_kinematics->cd(1);
    overlay(S, "h_QT", false, "QT or PT (GeV)", "Normalized entries", 0., 60., 0., 0.18);
    overlay(S, "h_PT", true,  "", "", 0, 0, 0, 0, /*open=*/true);

    {
        int n = 0;
        for (auto &s : S) if (s.draw) n++;
        TLegend *legend = new TLegend(0.2, 0.85 - 0.05 * (n + 1), 0.8, 0.85);
        legend->SetBorderSize(0);
        legend->SetNColumns(2);
        legend->AddEntry(new TH1F(), "QT", "");
        legend->AddEntry(new TH1F(), "PT", "");
        for (auto &s : S) {
            if (!s.draw) continue;
            legend->AddEntry(s.h["h_QT"], s.label, "pl");
            legend->AddEntry(s.h["h_PT"], s.label, "pl");
        }
        legend->Draw();
    }

    c_kinematics->cd(2);
    overlay(S, "h_Minv", false, "Dijet M_{inv} (GeV)", "Normalized entries", 40., 140., 0., 0.06);
    makeLegend(S, "h_Minv")->Draw();

    c_kinematics->cd(3);
    overlay(S, "h_y", false, "Dijet rapidity", "Normalized entries", -3., 3., 0., 1.);
    makeLegend(S, "h_y")->Draw();

    c_kinematics->Print("plots/dijet_kinematics/"+ outname + "_dijet_kinematics.pdf");

    // ------------------------------------------------------------------
    // Canvas 2: dN/dPHI, <cos(2PHI)> vs QT, <cos(4PHI)> vs QT
    // ------------------------------------------------------------------
    TCanvas *c_observables = new TCanvas("c_observables", "c_observables", 2400, 800);
    c_observables->Divide(3, 1);

    c_observables->cd(1);
    overlay(S, "h_PHI_signed", false, "#Phi (radians)", "1/N_{events}dN/d#Phi", 0, 0, 0., 0.5);
    makeLegend(S, "h_PHI_signed")->Draw();

    c_observables->cd(2);
    overlay(S, "p_h_cos2PHI_vs_QT", false, "QT (GeV)", "<cos(2#Phi)>", 0., 40., -0.5, 1.5);
    makeLegend(S, "p_h_cos2PHI_vs_QT")->Draw();

    c_observables->cd(3);
    overlay(S, "p_h_cos4PHI_vs_QT", false, "QT (GeV)", "<cos(4#Phi)>", 0., 40., -0.5, 1.5);
    makeLegend(S, "p_h_cos4PHI_vs_QT")->Draw();

    c_observables->Print("plots/dijet_kinematics/"+ outname + "_dijet_observables.pdf");
}