// ------- GLOBAL ----------

void SetGlobalStyle(int font = 43, float pixelSize = 28)
{
    // Color palette
    gStyle->SetPalette(kViridis);
    
    // Drawing options
    gStyle->SetOptTitle(0);
    gStyle->SetErrorX(1);

    // Axes (tick labels and titles), per axis
    gStyle->SetLabelFont(font, "XYZ");
    gStyle->SetLabelSize(pixelSize-4, "XYZ");
    gStyle->SetTitleFont(font, "XYZ");
    gStyle->SetTitleSize(pixelSize, "XYZ");

    // Histogram/pad title (empty string = the main title)
    gStyle->SetTitleFont(font, "");
    gStyle->SetTitleFontSize(pixelSize);

    // Legend
    gStyle->SetLegendFont(font);
    gStyle->SetLegendTextSize(pixelSize-4);

    // Stats box
    gStyle->SetOptStat(0);
    // gStyle->SetStatFont(font);
    // gStyle->SetStatFontSize(pixelSize);

    // Generic text (TText / TLatex / TPaveText / TPaveLabel)
    gStyle->SetTextFont(font);
    gStyle->SetTextSize(pixelSize-4);
}

// ------- CANVASES ----------

void formatCanvas1D(TCanvas *c, int width = 800, int height = 700) 
{
    c->SetCanvasSize(width, height);
    c->SetTopMargin(0.1);
    c->SetBottomMargin(0.15);
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.1);
}

void formatCanvas2D(TCanvas *c, int width = 800, int height = 700) 
{
    c->SetCanvasSize(width, height);
    c->SetTopMargin(0.1);
    c->SetBottomMargin(0.15);
    c->SetLeftMargin(0.15);
    c->SetRightMargin(0.15);
}

// Canvas with two stacked pads (main plot on top, pull/ratio below).
// Outer margins match formatCanvas1D as fractions of the full canvas height/width.
// split = fraction of the canvas height given to the bottom (pull) pad.
void formatCanvasPull(TCanvas *c, TPad *&pad_top, TPad *&pad_bot,
                      int width = 800, int height = 900, double split = 0.3)
{
    c->SetCanvasSize(width, height);
    c->cd();

    TString name = c->GetName();

    pad_top = new TPad(name + "_pad_top", "", 0., split, 1., 1.);
    pad_bot = new TPad(name + "_pad_bot", "", 0., 0., 1., split);

    // margins in pad units = (fraction of canvas) / (pad height fraction)
    pad_top->SetTopMargin(0.1 / (1. - split));
    pad_top->SetBottomMargin(0.02);    // x axis is drawn on the pull pad
    pad_top->SetLeftMargin(0.15);
    pad_top->SetRightMargin(0.1);

    pad_bot->SetTopMargin(0.03);
    pad_bot->SetBottomMargin(0.15 / split);
    pad_bot->SetLeftMargin(0.15);
    pad_bot->SetRightMargin(0.1);
    pad_bot->SetGridy();

    pad_top->Draw();
    pad_bot->Draw();
}

void draw_header() 
{
    TLatex *cms = new TLatex();
    cms->SetNDC();
    cms->SetTextAlign(11);
    cms->SetTextSize(28);
    cms->DrawLatex(0.15, 0.92, "#bf{CMS} #it{Internal}");

    TLatex *data = new TLatex();
    data->SetNDC();
    data->SetTextAlign(31);
    data->SetTextSize(28);
    data->DrawLatex(0.9, 0.92, "2023 PbPb (5.36 TeV)");
}

void draw_header_simulation() 
{
    TLatex *cms = new TLatex();
    cms->SetNDC();
    cms->SetTextAlign(11);
    cms->SetTextSize(28);
    cms->DrawLatex(0.15, 0.92, "#bf{CMS} #it{Simulation Internal}");

    TLatex *data = new TLatex();
    data->SetNDC();
    data->SetTextAlign(31);
    data->SetTextSize(28);
    data->DrawLatex(0.9, 0.92, "PYTHIA8 (#gamma-Pb 5.36 TeV)");
}

// ------- HISTOGRAMS ----------

void NormalizeHistogram1D(TH1F *&h, TString opt="")
{
    h->Scale(1/h->Integral(),opt);
}

void SetHistogramStyle1D(TH1F *&h, 
                         int color, int style, 
                         TString xlabel="", TString ylabel="",
                         double xmin=-999, double xmax=-999, 
                         double ymin=-999, double ymax=-999)
{
    if (ylabel=="") ylabel = "1/N dN/d" + xlabel;

    h->SetLineColor(color);
    h->SetMarkerColor(color);
    h->SetMarkerStyle(style);
    h->GetXaxis()->SetTitle(xlabel);
    h->GetYaxis()->SetTitle(ylabel);

    if (xmin>-999 && xmax>-999) h->GetXaxis()->SetRangeUser(xmin, xmax);
    if (ymin>-999 && ymax>-999) h->GetYaxis()->SetRangeUser(ymin, ymax);
}