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
    data->DrawLatex(0.9, 0.92, "2023 PbPb (5.36 TeV)");
}

void draw_jet_kinematics()
{
    gStyle->SetPalette(kViridis);
    gStyle->SetTitleSize(32, "XYZ");
    gStyle->SetLabelSize(28, "XYZ");
    gStyle->SetLegendTextSize(28);
    gStyle->SetPaintTextFormat("0.2f");

    // Load histograms
    TString sample = "beamA_qcd_pthat10";
    // TString sample = "hiforwardAll_2024rereco";
    TString suffix = "_noAddActCut_noRG_eta1p0";
    
    TFile *f = new TFile("histos/" + sample + "_jet_kinematics" + suffix + ".root"); // Created by plot_jet_kinematics.C
    TH1F *h_nref = (TH1F *) f->Get("h_nref");
    TH3F *h_nref_pt1_pt2 = (TH3F *) f->Get("h_nref_pt1_pt2");
    TH3F *h_nref_pt_eta_lead = (TH3F *) f->Get("h_nref_pt_eta_lead");
    TH3F *h_nref_pt_eta_sub = (TH3F *) f->Get("h_nref_pt_eta_sub");
    TH3F *h_nref_pt_eta_third = (TH3F *) f->Get("h_nref_pt_eta_third");
    TH3F *h_dijet_y_pt_balance_pt_third = (TH3F *) f->Get("h_dijet_y_pt_balance_pt_third");
    TH3F *h_dijet_y_dijet_pt_pt_third = (TH3F *) f->Get("h_dijet_y_dijet_pt_pt_third");

    // Make projections 
    TH2F *h_nref_pt_lead = (TH2F *) h_nref_pt_eta_lead->Project3D("xy");
    TH2F *h_nref_pt_sub = (TH2F *) h_nref_pt_eta_sub->Project3D("xy");
    TH2F *h_nref_pt_third = (TH2F *) h_nref_pt_eta_third->Project3D("xy");
    TH2F *h_pt1_pt2 = (TH2F *) h_nref_pt1_pt2->Project3D("zy");
    TH2F *h_pt_balance_pt_third = (TH2F *) h_dijet_y_pt_balance_pt_third->Project3D("zy");
    TH2F *h_dijet_pt_pt_third = (TH2F *) h_dijet_y_dijet_pt_pt_third->Project3D("zy");

    TH1F *h_pt_lead = (TH1F *) h_nref_pt_eta_lead->Project3D("y");
    h_pt_lead->SetMarkerStyle(kFullCircle);
    h_pt_lead->SetMarkerColor(cmsBlue);
    h_pt_lead->SetLineColor(cmsBlue);
    h_pt_lead->RebinX(5);

    TH1F *h_pt_sub = (TH1F *) h_nref_pt_eta_sub->Project3D("y");
    h_pt_sub->SetMarkerStyle(kFullSquare);
    h_pt_sub->SetMarkerColor(cmsLightBlue);
    h_pt_sub->SetLineColor(cmsLightBlue);
    h_pt_sub->RebinX(5);
    
    TH1F *h_pt_third = (TH1F *) h_nref_pt_eta_third->Project3D("y");
    h_pt_third->SetMarkerStyle(kFullTriangleUp);
    h_pt_third->SetMarkerColor(cmsViolet);
    h_pt_third->SetLineColor(cmsViolet);
    h_pt_third->RebinX(5);

    // ------------------------ Draw

    // nref
    TCanvas *c_nref = new TCanvas("c_nref", "x=nref", 800, 700);
    formatCanvas1D(c_nref);
    c_nref->SetLogy();

    h_nref->GetXaxis()->SetTitle("Number of jets in event");
    h_nref->GetYaxis()->SetTitle("Number of events");

    h_nref->Draw();
    draw_header();

    // lead pt vs sub pt
    TCanvas *c_pt1_pt2 = new TCanvas("c_pt1_pt2", "x=ptlead, y=ptsub", 800, 700);
    formatCanvas2D(c_pt1_pt2);
    c_pt1_pt2->SetLogz();
   
    h_pt1_pt2->GetYaxis()->SetTitle("p_{T}^{jet,sub}");
    h_pt1_pt2->GetXaxis()->SetTitle("p_{T}^{jet,lead}");
    h_pt1_pt2->GetYaxis()->SetTitleOffset(1.2);
    h_pt1_pt2->GetXaxis()->SetTitleOffset(1.2);

    h_pt1_pt2->Draw("colz");
    draw_header();

    TLine *line_pt1 = new TLine(30., 20., 30., 80.);
    line_pt1->SetLineWidth(2);
    line_pt1->SetLineColor(cmsOrange);
    line_pt1->Draw();

    TLine *line_pt2 = new TLine(30., 20., 80., 20.);
    line_pt2->SetLineWidth(2);
    line_pt2->SetLineColor(cmsOrange);
    line_pt2->Draw();

    c_pt1_pt2->Print("plots/"+sample+"_pt1_pt2"+suffix+".pdf");

    // nref vs lead pt
    TCanvas *c_nref_pt_lead = new TCanvas("c_nref_pt_lead", "x=ptlead, y=nref", 800, 700);
    formatCanvas2D(c_nref_pt_lead);
    c_nref_pt_lead->SetLogz();

    h_nref_pt_lead->GetYaxis()->SetTitle("Number of jets in event");
    h_nref_pt_lead->GetXaxis()->SetTitle("p_{T}^{jet,lead}");

    h_nref_pt_lead->Draw("colz");
    draw_header();

    c_nref_pt_lead->Print("plots/"+sample+"_nref_pt_lead"+suffix+".pdf");

    // nref vs sub pt
    TCanvas *c_nref_pt_sub = new TCanvas("c_nref_pt_sub", "x=ptsub, y=nref", 800, 700);
    formatCanvas2D(c_nref_pt_sub);
    c_nref_pt_sub->SetLogz();

    h_nref_pt_sub->GetYaxis()->SetTitle("Number of jets in event");
    h_nref_pt_sub->GetXaxis()->SetTitle("p_{T}^{jet,sub}");

    h_nref_pt_sub->Draw("colz");
    draw_header();

    c_nref_pt_sub->Print("plots/"+sample+"_nref_pt_sub"+suffix+".pdf");

    // nref vs third pt
    TCanvas *c_nref_pt_third = new TCanvas("c_nref_pt_third", "x=ptthird, y=nref", 800, 700);
    formatCanvas2D(c_nref_pt_third);
    c_nref_pt_third->SetLogz();

    h_nref_pt_third->GetYaxis()->SetTitle("Number of jets in event");
    h_nref_pt_third->GetXaxis()->SetTitle("p_{T}^{jet,third}");

    h_nref_pt_third->Draw("colz");
    draw_header();

    c_nref_pt_third->Print("plots/"+sample+"_nref_pt_third"+suffix+".pdf");

    // lead, sub, third pt (third pt=0 if nref<3)
    TCanvas *c_pt = new TCanvas("c_pt", "x=pt", 800, 700);
    formatCanvas1D(c_pt);
    c_pt->SetLogy();

    h_pt_lead->GetXaxis()->SetTitle("p_{T}^{jet}");
    h_pt_lead->GetYaxis()->SetTitle("Number of events");

    h_pt_lead->Draw();
    h_pt_sub->Draw("same");
    h_pt_third->Draw("same");
    draw_header();

    TLegend *leg_pt = new TLegend(0.6, 0.7, 0.85, 0.85);
    leg_pt->SetBorderSize(0);
    leg_pt->SetFillStyle(0);
    leg_pt->AddEntry(h_pt_lead, "Leading jet", "pl");
    leg_pt->AddEntry(h_pt_sub, "Subleading jet", "pl");
    leg_pt->AddEntry(h_pt_third, "Third jet", "pl");
    leg_pt->Draw();

    c_pt->Print("plots/"+sample+"_pt"+suffix+".pdf");

    // third pt vs dijet pt balance 
    TCanvas *c_pt_balance_pt_third = new TCanvas("c_pt_balance_pt_third", "x=(pt1+pt2)/2, y=ptthird", 800, 700);
    formatCanvas2D(c_pt_balance_pt_third);
    c_pt_balance_pt_third->SetLogz();

    h_pt_balance_pt_third->GetXaxis()->SetTitle("(p_{T}^{jet,lead}+p_{T}^{jet,sub})/2");
    h_pt_balance_pt_third->GetYaxis()->SetTitle("p_{T}^{jet,third}");

    h_pt_balance_pt_third->Draw("colz");
    draw_header();

    TProfile *prof_pt_balance_pt_third = h_pt_balance_pt_third->ProfileX("_pfx", 2, h_pt_balance_pt_third->GetNbinsY()); 
    prof_pt_balance_pt_third->SetLineColor(kRed);
    prof_pt_balance_pt_third->SetMarkerColor(kRed);
    prof_pt_balance_pt_third->SetMarkerStyle(20);
    prof_pt_balance_pt_third->Draw("same hist c");  

    TLegend *leg = new TLegend(0.5, 0.75, 0.7, 0.8);
    leg->SetFillStyle(0);
    leg->SetTextSize(24);
    leg->SetBorderSize(0);
    leg->SetMargin(0.2);
    leg->SetHeader("");
    leg->AddEntry(prof_pt_balance_pt_third, "<p_{T}^{jet,third}>, excl. 0", "l");
    leg->Draw();

    c_pt_balance_pt_third->Print("plots/"+sample+"_pt_balance_pt_third"+suffix+".pdf");

    // third pt vs dijet pt
    TCanvas *c_dijet_pt_pt_third = new TCanvas("c_dijet_pt_pt_third", "x=(pt1+pt2)/2, y=ptthird", 800, 700);
    formatCanvas2D(c_dijet_pt_pt_third);
    c_dijet_pt_pt_third->SetLogz();

    h_dijet_pt_pt_third->GetXaxis()->SetTitle("Dijet p_{T}");
    h_dijet_pt_pt_third->GetYaxis()->SetTitle("p_{T}^{jet,third}");

    h_dijet_pt_pt_third->Draw("colz");
    draw_header();

    TProfile *prof_dijet_pt_pt_third = h_dijet_pt_pt_third->ProfileX("_pfx", 2, h_dijet_pt_pt_third->GetNbinsY()); 
    prof_dijet_pt_pt_third->SetLineColor(kRed);
    prof_dijet_pt_pt_third->SetMarkerColor(kRed);
    prof_dijet_pt_pt_third->SetMarkerStyle(20);
    prof_dijet_pt_pt_third->Draw("same hist c");  

    leg->Draw();

    c_dijet_pt_pt_third->Print("plots/"+sample+"_dijet_pt_pt_third"+suffix+".pdf");
}