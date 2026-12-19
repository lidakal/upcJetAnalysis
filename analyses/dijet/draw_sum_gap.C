#include "../common/utils.h"
#include "../../cms_palette.h"

SetGlobalStyle();

// ---------------------------------------------------------------------------
// Configuration shared by all samples
// ---------------------------------------------------------------------------

const TString kSuffixMC = "_jteta1p0";
const TString kSuffixData  = "_0n0n_jteta1p0";
const double min_sumgap_l = 3.;

struct Sample {
    TString name;       // file name stem (without suffix)
    TString suffix;     // suffix after main file name
    TString label;      // sample label written on the canvas
    int     color;      // color of the gen distributions
    int     marker;     // gen full marker (without thresholds)
    int     markerOpen; // gen open marker (with thresholds)
    bool    draw;       // set to false to skip the sample
    TFile  *file;       // filled by openSamples()

    bool isData() const { return (name.Contains("hiforward") || name.Contains("hiemptybx")); }
};

// ---------------------------------------------------------------------------
// Configuration: edit this to add / remove / hide samples
// ---------------------------------------------------------------------------
std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;
    //          name                          suffix        legend label    color          full marker          open marker          draw
    s.push_back({"hiforwardAll_2024rereco",   kSuffixData,  "0n0n Data",    kBlack,        kFullCircle,         kOpenCircle,         true,  nullptr});
    s.push_back({"beamA_diffraction_pthat10", kSuffixMC,    "Diffraction",  cmsBlue,       kFullTriangleUp,     kOpenTriangleUp,     true,  nullptr});
    s.push_back({"beamA_qcd_pthat10",         kSuffixMC,    "QCD",          cmsViolet,     kFullTriangleDown,   kOpenTriangleDown,   true,  nullptr});
    s.push_back({"gmgm2qqbar_pthat10",        kSuffixMC,    "#gamma#gamma", cmsOrange,     kFullDiamond,        kOpenDiamond,        true,  nullptr});
    return s;
}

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

std::vector<Sample *> openSamples(std::vector<Sample> &samples)
{
    std::vector<Sample *> active;
    for (auto &s : samples) {
        if (!s.draw) continue;
        s.file = openFile("histos/"+s.name+"_sum_gap"+s.suffix+".root");
        if (!s.file) continue;
        active.push_back(&s);
    }
    return active;
}

// ---------------------------------------------------------------------------
// 2D sum gap plots per sample
// ---------------------------------------------------------------------------
void draw_sum_gap_2D(std::vector<Sample *> samples)
{
    for (auto s : samples) {
        auto name = s->name;
        auto suffix = s->suffix;
        auto header = (s->isData()) ? draw_header : draw_header_simulation;
        
        // plus - minus
        TCanvas *c_pm = new TCanvas("c_pm_" + name, "x=sumgap plus, y=sumgap minus", 800, 700);
        formatCanvas2D(c_pm);

        auto h_pm = (TH2F*) s->file->Get("h_sumgap_pm")->Clone("h_pm_" + name);
        h_pm->GetXaxis()->SetTitle("#sum#Delta#eta (plus)");
        h_pm->GetYaxis()->SetTitle("#sum#Delta#eta (minus)");
        
        h_pm->Draw("colz");

        header();

        c_pm->Print("plots/sumgap/" + name + "_sumgap_pm" + suffix + ".pdf");
        
        // smaller - larger
        TCanvas *c_sl = new TCanvas("c_sl_" + name, "x=sumgap smaller, y=sumgap larger", 800, 700);
        formatCanvas2D(c_sl);

        auto h_sl = (TH2F*) s->file->Get("h_sumgap_sl")->Clone("h_sl_" + name);
        h_sl->GetXaxis()->SetTitle("#sum#Delta#eta (smaller)");
        h_sl->GetYaxis()->SetTitle("#sum#Delta#eta (larger)");
        
        h_sl->Draw("colz");

        header();

        c_sl->Print("plots/sumgap/" + name + "_sumgap_sl" + suffix + ".pdf");
    }
}

// ---------------------------------------------------------------------------
// 1D sum gap plots (all samples)
// ---------------------------------------------------------------------------
void draw_sum_gap_1D(std::vector<Sample *> samples)
{
    std::vector<TH1F*> histos_p = {};
    std::vector<TH1F*> histos_m = {};
    std::vector<TH1F*> histos_s = {};
    std::vector<TH1F*> histos_l = {};

    TLegend *leg_p = new TLegend(0.2, 0.7, 0.5, 0.85);
    leg_p->SetBorderSize(0);
    leg_p->SetMargin(0.15);

    TLegend *leg_m = new TLegend(0.2, 0.7, 0.5, 0.85);
    leg_m->SetBorderSize(0);
    leg_m->SetMargin(0.15);

    for (auto s : samples) {
        auto name = s->name;
        auto label = s->label;
    
        auto h_pm = (TH2F*) s->file->Get("h_sumgap_pm")->Clone("h_pm_" + name);
        h_pm->RebinX(5);
        h_pm->RebinY(5);

        auto h_p  = (TH1F*) h_pm->ProjectionX()->Clone("h_pm_" + name);
        NormalizeHistogram1D(h_p);
        SetHistogramStyle1D(h_p, s->color, s->marker, "#sum#Delta#eta^{+}", "Normalized entries", 0., 6., 0., 0.3);
        leg_p->AddEntry(h_p, s->label, "pl");
        histos_p.push_back(h_p);

        auto h_m  = (TH1F*) h_pm->ProjectionY()->Clone("h_pm_" + name);
        NormalizeHistogram1D(h_m);
        SetHistogramStyle1D(h_m, s->color, s->markerOpen, "#sum#Delta#eta^{-}", "Normalized entries", 0., 6., 0., 0.3);
        leg_m->AddEntry(h_m, s->label, "pl");
        histos_m.push_back(h_m);

        auto h_sl = (TH2F*) s->file->Get("h_sumgap_sl")->Clone("h_sl_" + name);
        h_sl->RebinX(5);
        h_sl->RebinY(5);

        auto h_l  = (TH1F*) h_sl->ProjectionY()->Clone("h_sl_" + name);
        NormalizeHistogram1D(h_l);
        SetHistogramStyle1D(h_l, s->color, s->markerOpen, "#sum#Delta#eta^{>}", "Normalized entries", 0., 6., 0., 0.3);
        histos_l.push_back(h_l);

        auto h_s  = (TH1F*) h_sl->ProjectionX(TString(h_sl->GetName())+"_px", h_l->FindBin(min_sumgap_l))->Clone("h_sl_" + name);
        NormalizeHistogram1D(h_s);
        SetHistogramStyle1D(h_s, s->color, s->marker, "#sum#Delta#eta^{<}", "Normalized entries", 0., 6., 0., 0.3);
        histos_s.push_back(h_s);
    }

    auto header = (samples[0]->isData()) ? draw_header : draw_header_simulation;
    auto suffix = samples[0]->suffix;

    // plus - minus
    TCanvas *c_p = new TCanvas("c_p", "", 800, 700);
    formatCanvas1D(c_p);
    for (auto h : histos_p) h->Draw("same");
    leg_p->Draw();
    header();
    c_p->Print("plots/sumgap/sumgap_p" + suffix + ".pdf");    

    TCanvas *c_m = new TCanvas("c_m", "", 800, 700);
    formatCanvas1D(c_m);
    for (auto h : histos_m) h->Draw("same");
    leg_m->Draw();
    header();
    c_m->Print("plots/sumgap/sumgap_m" + suffix + ".pdf");    

    // smaller - larger
    TCanvas *c_s = new TCanvas("c_s", "", 800, 700);
    formatCanvas1D(c_s);
    for (auto h : histos_s) h->Draw("same");
    leg_p->Draw();
    header();
    c_s->Print("plots/sumgap/sumgap_s" + suffix + ".pdf");    

    TCanvas *c_l = new TCanvas("c_l", "", 800, 700);
    formatCanvas1D(c_l);
    for (auto h : histos_l) h->Draw("same");
    leg_m->Draw();
    header();
    c_l->Print("plots/sumgap/sumgap_l" + suffix + ".pdf");    
}

void draw_sum_gap()
{
    std::vector<Sample>   all     = makeSamples();
    std::vector<Sample *> samples = openSamples(all);

    draw_sum_gap_2D(samples);
    draw_sum_gap_1D(samples);
}