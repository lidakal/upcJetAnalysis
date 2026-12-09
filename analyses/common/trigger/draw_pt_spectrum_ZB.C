#include "../utils.h"
#include "../../../cms_palette.h"

SetGlobalStyle();

void draw_pt_spectrum_ZB()
{
    bool normalize = false;
    TString suffix = "_rawpt";

    // Load histograms
    TFile *f_16Jan2024 = new TFile("histos/HIZeroBiasAll_16Jan2024_pt_spectrum" + suffix + ".root");
    std::cout << "Loaded " << f_16Jan2024->GetName() << std::endl;
    TH1F *h_lead_pt_ZB_L1_16Jan2024 = (TH1F*) f_16Jan2024->Get("h_lead_pt_ZeroBias_L1")->Clone("h_lead_pt_ZB_L1_16Jan2024");
    TH1F *h_lead_pt_UPC_ZB_MinPixelCluster400_MaxPixelCluster10000_16Jan2024 = (TH1F*) f_16Jan2024->Get("h_lead_pt_UPC_ZeroBias")->Clone("h_lead_pt_UPC_ZB_MinPixelCluster400_MaxPixelCluster10000_16Jan2024");
    TH1F *h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelTrack_16Jan2024 = (TH1F*) f_16Jan2024->Get("h_lead_pt_UPC_ZeroBias_PixelTrack")->Clone("h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelTrack_16Jan2024");
    TH1F *h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelCluster400_16Jan2024 = (TH1F*) f_16Jan2024->Get("h_lead_pt_UPC_ZeroBias_PixelTrack_LowPt")->Clone("h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelCluster400_16Jan2024");
    TH1F *h_lead_pt_UPC_ZB_OR_16Jan2024 = (TH1F*) f_16Jan2024->Get("h_lead_pt_UPC_ZeroBias_OR")->Clone("h_lead_pt_UPC_ZB_OR_16Jan2024");
    TH1F *h_lead_pt_jet8_16Jan2024 = (TH1F*) f_16Jan2024->Get("h_lead_pt_jet8")->Clone("h_lead_pt_jet8_16Jan2024");

    TFile *f_14Feb2025 = new TFile("histos/HIZeroBiasAll_14Feb2025_pt_spectrum" + suffix + ".root");
    std::cout << "Loaded " << f_14Feb2025->GetName() << std::endl;
    TH1F *h_lead_pt_ZB_L1_14Feb2025 = (TH1F*) f_14Feb2025->Get("h_lead_pt_ZeroBias_L1")->Clone("h_lead_pt_ZB_L1_14Feb2025");
    TH1F *h_lead_pt_UPC_ZB_MinPixelCluster400_MaxPixelCluster10000_14Feb2025 = (TH1F*) f_14Feb2025->Get("h_lead_pt_UPC_ZeroBias")->Clone("h_lead_pt_UPC_ZB_MinPixelCluster400_MaxPixelCluster10000_14Feb2025");
    TH1F *h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelTrack_14Feb2025 = (TH1F*) f_14Feb2025->Get("h_lead_pt_UPC_ZeroBias_PixelTrack")->Clone("h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelTrack_14Feb2025");
    TH1F *h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelCluster400_14Feb2025 = (TH1F*) f_14Feb2025->Get("h_lead_pt_UPC_ZeroBias_PixelTrack_LowPt")->Clone("h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelCluster400_14Feb2025");
    TH1F *h_lead_pt_UPC_ZB_OR_14Feb2025 = (TH1F*) f_14Feb2025->Get("h_lead_pt_UPC_ZeroBias_OR")->Clone("h_lead_pt_UPC_ZB_OR_14Feb2025");
    TH1F *h_lead_pt_jet8_14Feb2025 = (TH1F*) f_14Feb2025->Get("h_lead_pt_jet8")->Clone("h_lead_pt_jet8_14Feb2025");

    // Draw histograms of each sample separately
    std::vector<TH1F*> histos_16Jan2024 = {
        h_lead_pt_ZB_L1_16Jan2024,
        h_lead_pt_UPC_ZB_MinPixelCluster400_MaxPixelCluster10000_16Jan2024,
        h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelTrack_16Jan2024,
        h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelCluster400_16Jan2024,
        h_lead_pt_UPC_ZB_OR_16Jan2024,
        h_lead_pt_jet8_16Jan2024
    };
    std::vector<TH1F*> histos_14Feb2025 = {
        h_lead_pt_ZB_L1_14Feb2025,
        h_lead_pt_UPC_ZB_MinPixelCluster400_MaxPixelCluster10000_14Feb2025,
        h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelTrack_14Feb2025,
        h_lead_pt_UPC_ZB_SinglePixelTrack_MaxPixelCluster400_14Feb2025,
        h_lead_pt_UPC_ZB_OR_14Feb2025,
        h_lead_pt_jet8_14Feb2025
    };
    std::vector<TString> labels = {
        "ZeroBias_L1",
        "UPC_ZeroBias_MinPixelCluster400_MaxPixelCluster10000",
        "UPC_ZeroBias_SinglePixelTrack_MaxPixelTrack",
        "UPC_ZeroBias_SinglePixelTrack_MaxPixelCluster400",
        "UPC_ZeroBias_OR",
        "UPC_SingleJet8_NotMBHF2AND_MaxPixelCluster50000"
    };
    std::vector<int> colors = {
        kBlack,
        cmsRed,
        cmsOrange,
        cmsYellow,
        cmsBlue,
        cmsViolet
    };
    std::vector<int> markers = {
        kFullCircle,
        kFullTriangleUp,
        kFullTriangleDown,
        kFullSquare,
        kFullDiamond,
        kFullStar
    };

    TCanvas *c_16Jan2024 = new TCanvas("c_16Jan2024", "c_16Jan2024", 800, 700);
    formatCanvas1D(c_16Jan2024);
    

    TCanvas *c_14Feb2025 = new TCanvas("c_14Feb2025", "c_14Feb2025", 800, 700);
    formatCanvas1D(c_14Feb2025);

    TLegend *leg_16Jan2024 = new TLegend(0.2, 0.62, 0.8, 0.87);
    leg_16Jan2024->SetBorderSize(0);
    leg_16Jan2024->SetMargin(0.15);
    leg_16Jan2024->SetHeader("16Jan2024 reco" + TString(suffix.Contains("rawpt") ? ", rawpt" : ""));
    leg_16Jan2024->SetTextSize(18);

    TLegend *leg_14Feb2025 = new TLegend(0.2, 0.62, 0.8, 0.87);
    leg_14Feb2025->SetBorderSize(0);
    leg_14Feb2025->SetMargin(0.15);
    leg_14Feb2025->SetHeader("14Feb2025 reco" + TString(suffix.Contains("rawpt") ? ", rawpt" : ""));
    leg_14Feb2025->SetTextSize(18);

    TString xlabel = "p_{T}^{jet,lead}";
    TString ylabel = normalize ? "Normalized entries" : "Entries";

    double ymin = 1e-1, ymax = 1e7;
    if (normalize) {
        ymin = 1e-6;
        ymax = 1e1;
    }

    for (int i=0; i<labels.size(); i++) {
        c_16Jan2024->cd();
        TH1F *h_16Jan2024 = histos_16Jan2024[i];
        if (normalize) NormalizeHistogram1D(h_16Jan2024);
        SetHistogramStyle1D(h_16Jan2024, colors[i], markers[i], xlabel, ylabel);
        h_16Jan2024->GetYaxis()->SetRangeUser(ymin, ymax);
        h_16Jan2024->Draw("pe same");
        leg_16Jan2024->AddEntry(h_16Jan2024, labels[i], "pl");

        c_14Feb2025->cd();
        TH1F *h_14Feb2025 = histos_14Feb2025[i];
        if (normalize) NormalizeHistogram1D(h_14Feb2025);
        SetHistogramStyle1D(h_14Feb2025, colors[i], markers[i], xlabel, ylabel);
        h_14Feb2025->GetYaxis()->SetRangeUser(ymin, ymax);
        h_14Feb2025->Draw("pe same");
        leg_14Feb2025->AddEntry(h_14Feb2025, labels[i], "pl");

    }
    
    c_16Jan2024->cd();
    c_16Jan2024->SetLogy();
    leg_16Jan2024->Draw();
    draw_header();
    c_16Jan2024->Print("plots/HIZeroBiasAll_16Jan2024_pt_spectrum" + suffix + ".pdf");

    c_14Feb2025->cd();
    c_14Feb2025->SetLogy();
    leg_14Feb2025->Draw();
    draw_header();
    c_14Feb2025->Print("plots/HIZeroBiasAll_14Feb2025_pt_spectrum" + suffix + ".pdf");

    // Draw 16Jan2024 vs 14Feb2025
    TCanvas *c_compare = new TCanvas("c_compare", "c_compare", 800, 700);
    formatCanvas1D(c_compare);  
    c_compare->SetLogy();

    TH1F *h_16Jan2024 = (TH1F *) h_lead_pt_UPC_ZB_OR_16Jan2024->Clone("h_16Jan2024");
    TH1F *h_14Feb2025 = (TH1F *) h_lead_pt_UPC_ZB_OR_14Feb2025->Clone("h_14Feb2025");
    if (normalize) {
        NormalizeHistogram1D(h_16Jan2024);
        NormalizeHistogram1D(h_14Feb2025);
    }
    SetHistogramStyle1D(h_16Jan2024, cmsBlue, kFullCircle, xlabel, ylabel);
    SetHistogramStyle1D(h_14Feb2025, cmsRed, kFullDiamond, xlabel, ylabel);

    h_16Jan2024->GetYaxis()->SetRangeUser(ymin, ymax);
    h_16Jan2024->Draw("pe");
    h_14Feb2025->Draw("pe same");
    draw_header();

    TLegend *leg_compare = new TLegend(0.2, 0.62, 0.8, 0.87);
    leg_compare->SetBorderSize(0);
    leg_compare->SetMargin(0.15);
    leg_compare->SetHeader("UPC_ZeroBias_OR" + TString(suffix.Contains("rawpt") ? ", rawpt" : ""));
    leg_compare->AddEntry(h_16Jan2024, "16Jan2024 reco", "pl");
    leg_compare->AddEntry(h_14Feb2025, "14Feb2025 reco", "pl");
    leg_compare->Draw();

    c_compare->Print("plots/HIZeroBiasAll_16Jan2024_vs_14Feb2025_pt_spectrum" + suffix + ".pdf");
}