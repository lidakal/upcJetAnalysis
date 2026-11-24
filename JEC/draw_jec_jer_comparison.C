#include "../cms_palette.h"
#include <algorithm>
#include <cmath>
#include <vector>

// ---------------------------------------------------------------------------
// One entry per curve to overlay. To add a sample, add ONE line in makeSamples().
// Each sample is one 3D histogram (x=refpt, y=jtpt/refpt, z=jteta) from one file.
// ---------------------------------------------------------------------------
struct Sample {
    TString name;        // base name of the file (also used to make unique histogram names)
    TString suffix;      // file suffix; file is histos/<name><suffix>.root
    TString key;         // name of the 3D histogram in that file
    TString label;       // legend label
    Int_t   color;
    Style_t marker;
    bool    draw;        // false = skip this sample
    TH3F   *h;           // filled by loadSample()
};

// A bin range (|eta| or refpt) used to slice the 3D histogram
struct Region {
    double  lo, hi;
    TString legend;      // shown as legend header on the canvas
};

// Suffixes shared by groups of samples
const TString kSuffix = "_kinematics_v2";

// ---------------------------------------------------------------------------
// Configuration: edit this to add / remove / hide samples
// ---------------------------------------------------------------------------
std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;

    // Files
    TString file26 = "beamA_diffraction_pthat10_MyFunction26EtaBinsJEC";

    //          name    suffix   key                                  legend label             color        marker           draw  h
    s.push_back({file26, kSuffix, "h_rawpt_jes_vs_refpt_vs_jteta",    "No JEC",                kBlack,      kFullCircle,     true,  nullptr});
    s.push_back({file26, kSuffix, "h_jtpt_jes_vs_refpt_vs_jteta",     "Forest JEC",            cmsViolet,   kFullDiamond,    true,  nullptr}); 
    s.push_back({file26, kSuffix, "h_corpt_jes_vs_refpt_vs_jteta",    "New JEC",               cmsBlue,     kFullTriangleUp, true,  nullptr});

    return s;
}

// |eta| regions for JES/JER vs refpt. lo = 0 means a single symmetric range [-hi, hi]
std::vector<Region> makeEtaRegions()
{
    return {
        {0.0,   1.305, "0.0 < |#eta| < 1.305"},    // barrel
        {1.305, 2.5,   "1.305 < |#eta| < 2.5"},    // endcap with tracker
        {2.5,   2.964, "2.5 < |#eta| < 2.964"},    // endcap without tracker
        {2.964, 5.191, "2.964 < |#eta| < 5.191"},  // forward
    };
}

// refpt regions for JES/JER vs jteta
std::vector<Region> makePtRegions()
{
    return {
        {5,  10, "5 < p_{T}^{ref} < 10"},
        {10, 15, "10 < p_{T}^{ref} < 15"},
        {15, 20, "15 < p_{T}^{ref} < 20"},
        {20, 30, "20 < p_{T}^{ref} < 30"},
        {30, 50, "30 < p_{T}^{ref} < 50"},
    };
}

// jteta bin edges used for the JES/JER fits. The jteta axis of every sample is rebinned to these
// edges (contents summed) BEFORE any projection or fit. Every edge must coincide with an existing
// bin edge of the input histograms. Return an empty vector to keep the existing bins.
std::vector<double> makeEtaBins()
{
    return {
        -5.191, -4.889, -4.538, -3.139,
        -2.964, -2.650,
        -2.500, -2.172, -1.740,
        -1.305, -1.044, -0.696, -0.348,
         0.000,
         0.348,  0.696,  1.044,  1.305,
         1.740,  2.172,  2.500,
         2.650,  2.964,
         3.139,  4.538,  4.889,  5.191,
    };
}

// refpt bin edges (GeV) used for the JES/JER fits. Same rules as makeEtaBins(): the refpt axis of
// every sample is rebinned to these edges BEFORE any projection or fit, every edge must coincide
// with an existing bin edge, and an empty vector keeps the existing bins.
std::vector<double> makeRefptBins()
{
    return {0, 5, 10, 15, 20, 30, 50, 100};
}

// ---------------------------------------------------------------------------
// Plot formatting
// ---------------------------------------------------------------------------
void drawHeader()
{
    TLatex *latex = new TLatex();
    latex->SetNDC();
    latex->SetTextSize(26);
    latex->DrawLatex(0.15, 0.92, "#bf{CMS} #it{Simulation}");
    latex->DrawLatex(0.48, 0.92, "PYTHIA8 GNucleus (5.36 TeV)");
}

void formatCanvas(TCanvas *c)
{
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.05);
    c->SetBottomMargin(0.15);
    c->SetTopMargin(0.1);
}

void formatGraph(TGraph *gr, TString xlabel, TString ylabel, Int_t color)
{
    // Need to be run after Draw()

    gr->GetXaxis()->SetTitle(xlabel);
    gr->GetXaxis()->SetTitleSize(28);
    gr->GetXaxis()->SetTitleOffset(1.2);
    gr->GetXaxis()->SetLabelSize(22);

    gr->GetYaxis()->SetTitle(ylabel);
    gr->GetYaxis()->SetTitleSize(28);
    gr->GetYaxis()->SetTitleOffset(1.7);
    gr->GetYaxis()->SetLabelSize(22);
    if (ylabel.Contains("JES")) gr->GetYaxis()->SetRangeUser(0.8, 1.4);
    else if (ylabel.Contains("JER")) gr->GetYaxis()->SetRangeUser(0, 1.0);

    // use this for no JEC and vs refpt for std+gaus
    // if (ylabel.Contains("JES")) gr->GetYaxis()->SetRangeUser(0., 2.);
    // else if (ylabel.Contains("JER")) gr->GetYaxis()->SetRangeUser(0, 1.0);

    if (xlabel.Contains("p_{T}^{ref}")) gr->GetXaxis()->SetRangeUser(5, 50);
    else if (xlabel.Contains("#eta")) gr->GetXaxis()->SetRangeUser(-5.2, 5.2);

    gr->SetLineWidth(4);
    gr->SetLineColor(color);
    gr->SetMarkerColor(color);
}

// Overlay one graph per sample on a canvas (gr[i] belongs to S[i]; nullptr = not drawn),
// add header + legend, and save as png.
void drawGraphs(const TString &name, std::vector<Sample> &S, std::vector<TGraph *> &gr,
                const TString &xlabel, const TString &ylabel, const TString &legHeader, double legX1)
{
    int n = 0;
    for (auto g : gr) if (g) n++;
    if (n == 0) return;

    TCanvas *c = new TCanvas(name, "", 700, 600);
    bool first = true;
    for (size_t i = 0; i < gr.size(); ++i) {
        if (!gr[i]) continue;
        gr[i]->Draw(first ? "APZ" : "P same");
        first = false;
    }

    formatCanvas(c);
    for (size_t i = 0; i < gr.size(); ++i) {
        if (!gr[i]) continue;
        formatGraph(gr[i], xlabel, ylabel, S[i].color);
        gr[i]->SetMarkerStyle(S[i].marker);
    }
    drawHeader();

    TLegend *leg = new TLegend(legX1, 0.85 - 0.05 * (n + 1), 0.9, 0.85);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(22);
    leg->SetHeader(legHeader);
    for (size_t i = 0; i < gr.size(); ++i)
        if (gr[i]) leg->AddEntry(gr[i], S[i].label, "pl");
    leg->Draw();

    c->Print("plots/" + name + ".png");
}

// Short tag for canvas names, e.g. "eta1p305_2p5"
TString regionTag(const TString &prefix, const Region &r)
{
    TString t = Form("%s%g_%g", prefix.Data(), r.lo, r.hi);
    t.ReplaceAll(".", "p");
    return t;
}

// ---------------------------------------------------------------------------
// Loading
// ---------------------------------------------------------------------------
// All bin edges of an axis (works for fixed and variable binning)
std::vector<double> axisEdges(TAxis *a)
{
    int n = a->GetNbins();
    std::vector<double> e(n + 1);
    for (int i = 1; i <= n; ++i) e[i - 1] = a->GetBinLowEdge(i);
    e[n] = a->GetBinUpEdge(n);
    return e;
}

// True if e coincides (within 1e-3) with a bin edge of axis a
bool isBinEdge(TAxis *a, double e)
{
    int b = std::max(1, std::min(a->GetNbins(), a->FindBin(e)));
    double d = std::min(std::abs(a->GetBinLowEdge(b) - e), std::abs(a->GetBinUpEdge(b) - e));
    return d <= 1e-3;
}

// Rebin the x axis (refpt) and the z axis (jteta) of a 3D histogram to the given edges by summing
// bin contents. Errors are added in quadrature. The y binning is kept. An empty edge list keeps the
// existing binning of that axis. Bins of h that fall outside the new range are dropped.
TH3F *rebinXZ(TH3F *h, const std::vector<double> &xEdges, const std::vector<double> &zEdges, const TString &newName)
{
    TAxis *ax = h->GetXaxis(), *ay = h->GetYaxis(), *az = h->GetZaxis();
    int nx = ax->GetNbins(), ny = ay->GetNbins(), nz = az->GetNbins();

    std::vector<double> xe = xEdges.size() > 1 ? xEdges : axisEdges(ax);
    std::vector<double> ze = zEdges.size() > 1 ? zEdges : axisEdges(az);
    std::vector<double> ye = axisEdges(ay);

    // New edges must line up with existing bin edges, otherwise bins would be split
    for (double e : xe)
        if (!isBinEdge(ax, e))
            std::cerr << "WARNING: refpt edge " << e << " is not an existing bin edge of " << h->GetName()
                      << "; contents are assigned by bin center" << std::endl;
    for (double e : ze)
        if (!isBinEdge(az, e))
            std::cerr << "WARNING: jteta edge " << e << " is not an existing bin edge of " << h->GetName()
                      << "; contents are assigned by bin center" << std::endl;

    int nxNew = (int) xe.size() - 1, nzNew = (int) ze.size() - 1;
    TH3F *hn = new TH3F(newName, h->GetTitle(), nxNew, xe.data(), ny, ye.data(), nzNew, ze.data());
    hn->SetDirectory(0);
    hn->Sumw2();
    hn->GetXaxis()->SetTitle(ax->GetTitle());
    hn->GetYaxis()->SetTitle(ay->GetTitle());
    hn->GetZaxis()->SetTitle(az->GetTitle());

    for (int iz = 1; iz <= nz; ++iz) {
        int jz = hn->GetZaxis()->FindBin(az->GetBinCenter(iz));
        if (jz < 1 || jz > nzNew) continue;   // outside the new jteta range
        for (int ix = 1; ix <= nx; ++ix) {
            int jx = hn->GetXaxis()->FindBin(ax->GetBinCenter(ix));
            if (jx < 1 || jx > nxNew) continue;   // outside the new refpt range
            for (int iy = 1; iy <= ny; ++iy) {
                double c = h->GetBinContent(ix, iy, iz);
                double e = h->GetBinError(ix, iy, iz);
                double eOld = hn->GetBinError(jx, iy, jz);
                hn->SetBinContent(jx, iy, jz, hn->GetBinContent(jx, iy, jz) + c);
                hn->SetBinError(jx, iy, jz, std::sqrt(eOld * eOld + e * e));
            }
        }
    }
    hn->SetEntries(h->GetEntries());

    std::cout << "Rebinned " << h->GetName() << ": refpt " << nx << " -> " << nxNew
              << " bins, jteta " << nz << " -> " << nzNew << " bins" << std::endl;
    return hn;
}

void loadSample(Sample &s)
{
    TString fname = "histos/" + s.name + s.suffix + ".root";
    TFile *f = TFile::Open(fname);
    if (!f || f->IsZombie()) {
        std::cerr << "ERROR: cannot open " << fname << std::endl;
        return;
    }
    std::cout << s.name << ": Loaded " << f->GetName() << std::endl;

    TH3F *orig = (TH3F *) f->Get(s.key);
    if (!orig) {
        std::cerr << "ERROR: " << s.key << " missing in " << fname << std::endl;
        f->Close();
        return;
    }
    TString hname = s.key + "_" + s.name + s.suffix;
    std::vector<double> ptBins  = makeRefptBins();
    std::vector<double> etaBins = makeEtaBins();
    if (ptBins.size() > 1 || etaBins.size() > 1) {
        s.h = rebinXZ(orig, ptBins, etaBins, hname);   // new histogram, already detached from the file
    } else {
        s.h = (TH3F *) orig->Clone(hname);
        s.h->SetDirectory(0);   // detach from the file so it can be closed
    }
    f->Close();
}

// ---------------------------------------------------------------------------
// Projections and fits
// ---------------------------------------------------------------------------
// Project onto (y=jtpt/refpt, x=refpt) for |jteta| in [lo, hi). lo = 0: single range [-hi, hi).
// NB: `tag` goes into the Project3D option string, so it must not contain the letters x, y, z, e, o, d.
TH2 *projectEtaRegion(TH3 *h3d, double lo, double hi, const TString &tag)
{
    TAxis *z = h3d->GetZaxis();
    TH2 *h2d;
    if (lo <= 0) {
        z->SetRange(z->FindBin(-hi), z->FindBin(hi - 1e-2));
        h2d = (TH2 *) h3d->Project3D(tag + "_yx");
        z->SetRange();   // reset range
    } else {
        z->SetRange(z->FindBin(-hi), z->FindBin(-lo - 1e-2));
        h2d = (TH2 *) h3d->Project3D(tag + "_yx");
        z->SetRange();
        z->SetRange(z->FindBin(lo), z->FindBin(hi - 1e-2));
        h2d->Add((TH2 *) h3d->Project3D(tag + "_2_yx"));
        z->SetRange();
    }
    return h2d;
}

// Project onto (y=jtpt/refpt, z=jteta) for refpt in [lo, hi)
TH2 *projectPtRegion(TH3 *h3d, double lo, double hi, const TString &tag)
{
    TAxis *x = h3d->GetXaxis();
    x->SetRange(x->FindBin(lo), x->FindBin(hi - 1e-2));
    TH2 *h2d = (TH2 *) h3d->Project3D(tag + "_yz");
    x->SetRange();   // reset range
    return h2d;
}

// h has x = binning variable (refpt or jteta, named by binName), y = jtpt/refpt.
// For each x bin, fit jtpt/refpt with a gaussian: JES = mean, JER = sigma.
std::pair<TGraph *, TGraph *> get_jes_jer(TH2 *h, const TString &binName, bool warnSmallSigma)
{
    std::cout << "Calculating JES and JER vs " << binName << " from " << h->GetName() << std::endl;
    int nX = h->GetNbinsX();
    TGraph *jes = new TGraph();
    TGraph *jer = new TGraph();

    int iN = 0;
    for (int ix = 1; ix <= nX; ix++) {
        TH1D *proj = h->ProjectionY(Form("proj_%d", ix), ix, ix);

        // avoid empty bins
        if (proj->GetEntries() < 20) {
            // std::cout << "Skipping " << binName << " bin " << h->GetXaxis()->GetBinCenter(ix)
            //           << " due to low statistics (" << proj->GetEntries() << " entries)" << std::endl;
            delete proj;
            continue;
        }

        TF1 *fit = new TF1(Form("fit_%d", ix), "gaus", 0.5, 1.5);
        proj->Fit(fit, "QN");  // Q = quiet

        double mean  = fit->GetParameter(1);
        double sigma = fit->GetParameter(2);

        std::cout << "gaus mean=" << mean << ", peak=" << proj->GetXaxis()->GetBinCenter(proj->GetMaximumBin()) << std::endl;

        auto c = new TCanvas("c","", 800,600);
        proj->Draw("pe1");
        fit->Draw("same");
        c->Print("test.pdf");

        if (warnSmallSigma && sigma < 0.1)
            std::cout << "bin " << h->GetXaxis()->GetBinCenter(ix) << ": " << mean << " +/- " << sigma << std::endl;

        jes->SetPoint(iN, h->GetXaxis()->GetBinCenter(ix), mean);
        jer->SetPoint(iN, h->GetXaxis()->GetBinCenter(ix), sigma);
        iN++;

        delete fit;
        delete proj;
    }

    return std::pair<TGraph *, TGraph *>(jes, jer);
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------
void draw_jec_jer_comparison()
{
    gStyle->SetErrorX(0.5);

    TString outname = "jec_comparison";

    std::vector<Sample> S = makeSamples();
    for (auto &s : S) if (s.draw) loadSample(s);

    auto active = [](const Sample &s) { return s.draw && s.h; };

    std::vector<Region> etaRegions = makeEtaRegions();
    std::vector<Region> ptRegions  = makePtRegions();

    // Region limits should coincide with bin edges, otherwise a slice is wider/narrower than its label says
    for (auto &s : S) {
        if (!active(s)) continue;
        for (auto &r : etaRegions)
            for (double e : {r.lo, r.hi})
                if (!isBinEdge(s.h->GetZaxis(), e))
                    std::cerr << "WARNING: |eta| region limit " << e << " is not a jteta bin edge (" << r.legend << ")" << std::endl;
        for (auto &r : ptRegions)
            for (double e : {r.lo, r.hi})
                if (!isBinEdge(s.h->GetXaxis(), e))
                    std::cerr << "WARNING: refpt region limit " << e << " is not a refpt bin edge (" << r.legend << ")" << std::endl;
        break;   // all samples share the same binning after rebinning
    }

    // --------------------------------------//
    //           DRAW BY JTETA               //
    //   one canvas per |eta| region,        //
    //   all samples overlaid                //
    // --------------------------------------//
    for (size_t r = 0; r < etaRegions.size(); ++r) {
        std::vector<TGraph *> jes(S.size(), nullptr), jer(S.size(), nullptr);
        for (size_t i = 0; i < S.size(); ++i) {
            if (!active(S[i])) continue;
            TH2 *h2d = projectEtaRegion(S[i].h, etaRegions[r].lo, etaRegions[r].hi, Form("C%d", (int) r));
            auto g = get_jes_jer(h2d, "refpt", false);
            jes[i] = g.first;
            jer[i] = g.second;
            break;
        }
        TString tag = regionTag("eta", etaRegions[r]);
        drawGraphs("jes_vs_refpt_" + tag + "_" + outname, S, jes, "p_{T}^{ref} (GeV)", "JES", etaRegions[r].legend, 0.4);
        drawGraphs("jer_vs_refpt_" + tag + "_" + outname, S, jer, "p_{T}^{ref} (GeV)", "JER", etaRegions[r].legend, 0.4);
    }

    // --------------------------------------//
    //           DRAW BY REFPT               //
    //   one canvas per refpt region,        //
    //   all samples overlaid                //
    // --------------------------------------//
    // for (size_t r = 0; r < ptRegions.size(); ++r) {
    //     std::vector<TGraph *> jes(S.size(), nullptr), jer(S.size(), nullptr);
    //     for (size_t i = 0; i < S.size(); ++i) {
    //         if (!active(S[i])) continue;
    //         TH2 *h2d = projectPtRegion(S[i].h, ptRegions[r].lo, ptRegions[r].hi, Form("ptbin%d", (int) r + 1));
    //         auto g = get_jes_jer(h2d, "jteta", true);
    //         jes[i] = g.first;
    //         jer[i] = g.second;
    //     }
    //     TString tag = regionTag("refpt", ptRegions[r]);
    //     drawGraphs("jes_vs_jteta_" + tag + "_" + outname, S, jes, "#eta^{jet}", "JES", ptRegions[r].legend, 0.4);
    //     drawGraphs("jer_vs_jteta_" + tag + "_" + outname, S, jer, "#eta^{jet}", "JER", ptRegions[r].legend, 0.4);
    // }
}