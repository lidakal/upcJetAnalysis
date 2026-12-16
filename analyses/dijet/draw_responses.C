#include "../../cms_palette.h"
#include "../common/utils.h"

// Draws the response matrices written by fill_dijet_response_2D.C
//   - 1D responses:  h_resp2D_{jtpt,jteta,yjj}{,_half0,_half1}   (plain TH2, read directly)
//   - 2D responses:  resp_{cos2PHI,cos4PHI}{,_half0,_half1}_yjj<N> (RooUnfoldResponse objects;
//                    the (qt,cos) bins are flattened by RooUnfold: index = iqt + nqt*icos)
//
// Normalization: every ROW sums to 1. Rows are the gen bins (y axis), so each cell
// is P(reco bin | gen bin), summed over the reco bins inside the histogram range.
// Rows with no entries stay empty.

SetGlobalStyle();
const TString kSuffix = "_jteta1p0";

// binning used in fill_dijet_response_2D.C: must match
const int nqt_bins  = 8;
const int ncos_bins = 20;
const int nyjj_bins = 8;
const double yjj_bins[nyjj_bins+1] = {
    -1.00, -0.75, -0.50, -0.25, 0.00, 0.25, 0.50, 0.75, 1.00
};

struct Sample {
    TString name;       // file name stem (without suffix)
    TString label;      // sample label written on the canvas
    bool    draw;       // set to false to skip the sample
    TFile  *file;       // filled by openSamples()
};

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

std::vector<Sample> makeSamples()
{
    std::vector<Sample> s;
    //          name                   legend label        draw
    s.push_back({"beamA_diffraction_pthat10", "Diffraction (MC)",  true, nullptr});
    return s;
}

std::vector<Sample *> openSamples(std::vector<Sample> &samples)
{
    std::vector<Sample *> active;
    for (auto &s : samples) {
        if (!s.draw) continue;
        s.file = openFile("histos/"+s.name+"_dijet_response_2D"+kSuffix+".root");
        if (!s.file) continue;
        active.push_back(&s);
    }
    return active;
}

// scale every row (fixed y = gen bin) so that the sum over x (reco) bins is 1
void normalizeRows(TH2 *h)
{
    const int nx = h->GetNbinsX();
    const int ny = h->GetNbinsY();
    for (int iy = 1; iy <= ny; iy++) {
        double sum = 0.;
        for (int ix = 1; ix <= nx; ix++) sum += h->GetBinContent(ix, iy);
        if (sum <= 0.) continue;
        for (int ix = 1; ix <= nx; ix++) {
            h->SetBinContent(ix, iy, h->GetBinContent(ix, iy) / sum);
            h->SetBinError(ix, iy, h->GetBinError(ix, iy) / sum);
        }
    }
}

// draw one row-normalized response matrix
//   block > 0 : the axes are flattened (qt,cos) bins with `block` qt bins per cos bin;
//               dashed lines are drawn between the cos blocks and no numbers are printed
void draw_matrix(Sample *s, TH2 *h_, TString name, TString outname, int block = 0)
{
    TCanvas *c = new TCanvas("c_" + name, name, 800, 700);
    formatCanvas2D(c);

    auto h = (TH2 *) h_->Clone(name);
    h->SetDirectory(0);
    normalizeRows(h);
    h->SetMinimum(0.);
    h->SetMaximum(1.);
    h->GetZaxis()->SetTitle("P(reco | gen)");

    if (block > 0) {
        h->Draw("colz");

        // separate the cos blocks: each one holds `block` qt bins
        const int nbins = h->GetNbinsX();
        for (int ib = block; ib < nbins; ib += block) {
            double xe = h->GetXaxis()->GetBinLowEdge(ib + 1);
            double ye = h->GetYaxis()->GetBinLowEdge(ib + 1);

            auto lx = new TLine(xe, h->GetYaxis()->GetXmin(), xe, h->GetYaxis()->GetXmax());
            auto ly = new TLine(h->GetXaxis()->GetXmin(), ye, h->GetXaxis()->GetXmax(), ye);
            for (auto l : {lx, ly}) {
                l->SetLineColorAlpha(kBlack, 0.4);
                l->SetLineStyle(kDashed);
                l->SetLineWidth(1);
                l->Draw();
            }
        }
    } else if (h->GetNbinsX() * h->GetNbinsY() <= 400) {
        // print the numbers in the cells for small matrices
        gStyle->SetPaintTextFormat("4.2f");
        h->SetMarkerSize(500);
        h->Draw("colz text");
    } else {
        h->Draw("colz");
    }

    draw_header_simulation();
    c->Print("plots/responses/" + outname + kSuffix + ".pdf");
}

// 1D responses (jtpt, jteta, yjj), full / half0 / half1
void draw_response_1D(std::vector<Sample *> samples,
                      std::vector<TString> vars,
                      std::vector<TString> halves = {"", "_half0", "_half1"})
{
    for (auto s : samples) {
        for (auto var : vars) {
            for (auto half : halves) {
                TString hname = "h_resp2D_" + var + half;
                auto h = (TH2 *) s->file->Get(hname);
                if (!h) {
                    std::cout << "WARNING: " << hname << " not found in " << s->name << std::endl;
                    continue;
                }
                draw_matrix(s, h, hname + "_" + s->name, s->name + "_response_" + var + half);
            }
        }
    }
}

// 2D (qt, cos) responses, one per yjj bin, full / half0 / half1,
// taken from the RooUnfoldResponse objects
void draw_response_2D(std::vector<Sample *> samples,
                      std::vector<TString> obs,
                      std::vector<TString> halves = {"", "_half0", "_half1"})
{
    for (auto s : samples) {
        for (auto o : obs) {
            for (auto half : halves) {
                for (int iy = 0; iy < nyjj_bins; iy++) {
                    TString suffix = o + half + Form("_yjj%d", iy);
                    TString rname  = "resp_" + suffix;

                    auto resp = (RooUnfoldResponse *) s->file->Get(rname);
                    if (!resp) {
                        std::cout << "WARNING: " << rname << " not found in " << s->name << std::endl;
                        continue;
                    }

                    // x = reco (measured), y = gen (truth), bins flattened as iqt + nqt*icos
                    const TH2D *hresp = (TH2D*) resp->Hresponse();
                    if (hresp->GetNbinsX() != nqt_bins * ncos_bins) {
                        std::cout << "WARNING: " << rname << " has " << hresp->GetNbinsX()
                                  << " bins, expected " << nqt_bins * ncos_bins << std::endl;
                    }

                    TH2D *h = (TH2D *) hresp->Clone(rname + "_" + s->name);
                    h->SetDirectory(0);
                    h->SetTitle(Form("%s, %.2f < y_{jj} < %.2f;reco (qt, %s) bin;gen (qt, %s) bin",
                                     o.Data(), yjj_bins[iy], yjj_bins[iy+1], o.Data(), o.Data()));

                    draw_matrix(s, h, rname + "_" + s->name, s->name + "_response_" + suffix, nqt_bins);
                    delete h;
                }
            }
        }
    }
}

void draw_responses()
{
    std::vector<Sample>   all     = makeSamples();
    std::vector<Sample *> samples = openSamples(all);

    std::vector<TString> vars1D = {
        "jtpt", "jteta", "yjj"
    };
    draw_response_1D(samples, vars1D);

    std::vector<TString> obs2D = {
        "cos2PHI", "cos4PHI"
    };
    draw_response_2D(samples, obs2D);
}