#include "../../../cms_palette.h"
#include "../utils.h"

SetGlobalStyle();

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
    data->DrawLatex(0.95, 0.92, "PbPb 1.67 nb^{-1} (5.36 TeV)");
}

void draw_trigger_efficiency_vs_ZB()
{
    // Load histograms

    TFile *f_fwd = new TFile("histos/HIForwardAll_14Feb2025_pt_spectrum.root"); // Created by plot_pt_spectrum.C
    TH1F *h_lead_pt_jet8_fwd = (TH1F*) f_fwd->Get("h_lead_pt_jet8")->Clone("h_lead_pt_jet8_fwd");

    TFile *f_zb = new TFile("histos/HIZeroBiasAll_14Feb2025_pt_spectrum.root"); // Created by plot_pt_spectrum.C
    TH1F *h_lead_pt_ZB_zb = (TH1F*) f_zb->Get("h_lead_pt_ZB")->Clone("h_lead_pt_ZB_zb");
    TH1F *h_lead_pt_ZeroBias_zb = (TH1F*) f_zb->Get("h_lead_pt_ZeroBias")->Clone("h_lead_pt_ZeroBias_zb");
    TH1F *h_lead_pt_ZeroBias_PixelTrack_zb = (TH1F*) f_zb->Get("h_lead_pt_ZeroBias_PixelTrack")->Clone("h_lead_pt_ZeroBias_PixelTrack_zb");
    TH1F *h_lead_pt_ZeroBias_PixelTrack_LowPt_zb = (TH1F*) f_zb->Get("h_lead_pt_ZeroBias_PixelTrack_LowPt")->Clone("h_lead_pt_ZeroBias_PixelTrack_LowPt_zb");
    TH1F *h_lead_pt_ZeroBias_HighRateRAW_zb = (TH1F*) f_zb->Get("h_lead_pt_ZeroBias_HighRateRAW")->Clone("h_lead_pt_ZeroBias_HighRateRAW_zb");
    
    // Calculate efficiency

    

    // Draw
    TCanvas *c_pt = new TCanvas("c_pt", "c_pt", 800, 700);
    c_pt->SetTopMargin(0.1);
    c_pt->SetBottomMargin(0.15);
    c_pt->SetLeftMargin(0.15);
    c_pt->SetRightMargin(0.05);
    
    for (auto h : {
        h_lead_pt_jet8_fwd,
        h_lead_pt_ZB_zb,
        h_lead_pt_ZeroBias_zb,
        h_lead_pt_ZeroBias_PixelTrack_zb,
        h_lead_pt_ZeroBias_PixelTrack_LowPt_zb,
        h_lead_pt_ZeroBias_HighRateRAW_zb
    }) {
        h->GetXaxis()->SetRangeUser(20,60);
        NormalizeHistogram1D(h);
    }

    SetHistogramStyle1D(h_lead_pt_jet8_fwd, cmsBlue, kFullCircle, "p_{T}^{jet,lead}", "", 20., 60., 1e-6, 1e3);
    SetHistogramStyle1D(h_lead_pt_ZB_zb, cmsRed, kFullTriangleUp);
    // SetHistogramStyle1D(h_lead_pt_ZeroBias_zb, cmsViolet, kFullTriangleDown);
    // SetHistogramStyle1D(h_lead_pt_ZeroBias_PixelTrack_zb, cmsOrange, kFullSquare);
    // SetHistogramStyle1D(h_lead_pt_ZeroBias_PixelTrack_LowPt_zb, cmsYellow, kFullDiamond);
    SetHistogramStyle1D(h_lead_pt_ZeroBias_HighRateRAW_zb, cmsViolet, kFullTriangleDown);

    h_lead_pt_jet8_fwd->Draw("pe1");
    h_lead_pt_ZB_zb->Draw("pe1 same");
    // h_lead_pt_ZeroBias_zb->Draw("pe1 same");
    // h_lead_pt_ZeroBias_PixelTrack_zb->Draw("pe1 same");
    // h_lead_pt_ZeroBias_PixelTrack_LowPt_zb->Draw("pe1 same");
    h_lead_pt_ZeroBias_HighRateRAW_zb->Draw("pe1 same");
    
    TLegend *leg = new TLegend(0.2, 0.65, 0.9, 0.9);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetMargin(0.1);
    leg->SetTextSize(20);
    leg->SetHeader("");
    leg->AddEntry(h_lead_pt_jet8_fwd, "HIUPC_SingleJet8_NotMBHF2AND_MaxPixelCluster50000", "pl");
    // leg->AddEntry(h_lead_pt_ZeroBias_PixelTrack_zb, "HIUPC_ZeroBias_SinglePixelTrack_MaxPixelTrack", "pl");
    // leg->AddEntry(h_lead_pt_ZeroBias_PixelTrack_LowPt_zb, "HIUPC_ZeroBias_SinglePixelTrackLowPt_MaxPixelCluster400", "pl");
    // leg->AddEntry(h_lead_pt_ZeroBias_zb, "HIUPC_ZeroBias_MinPixelCluster400_MaxPixelCluster10000", "pl");
    leg->AddEntry(h_lead_pt_ZB_zb, "HIUPC_ZeroBias all (OR)", "pl");
    leg->AddEntry(h_lead_pt_ZeroBias_HighRateRAW_zb, "HIZeroBias_HighRateRAW", "pl");
    leg->Draw();

    draw_header();
    
    c_pt->SetLogy();
    c_pt->Print("plots/pt_spectrum.pdf");

    TH1F *h_eff = (TH1F *) h_lead_pt_jet8_fwd->Clone("h_eff");
    h_eff->Divide(h_lead_pt_ZeroBias_HighRateRAW_zb);

    TCanvas *c_eff = new TCanvas("c_eff", "c_eff", 800, 700);
    c_eff->SetTopMargin(0.1);
    c_eff->SetBottomMargin(0.15);
    c_eff->SetLeftMargin(0.15);
    c_eff->SetRightMargin(0.05);

    SetHistogramStyle1D(h_eff, cmsBlue, kFullCircle, "p_{T}^{jet, lead} (GeV)", "Triger efficiency", 20, 60, 0., 10);

    h_eff->Draw("pe1");
    
    draw_header();

    TLine *line = new TLine(30., 0.4, 30., 1.1);
    line->SetLineStyle(2);
    line->SetLineColor(kBlack);
    line->Draw();

    c_eff->Print("plots/jet8_trigger_efficiency_vs_ZB.pdf");
}