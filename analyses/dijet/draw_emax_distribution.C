#include "../../cms_palette.h"
#include "../common/utils.h"

SetGlobalStyle();

const bool kDrawEmax = true;
const bool kDrawEth = true;
    
// const TString my_sample = "beamA_diffraction_pthat10";
const TString my_sample = "hiemptybx_16Jan2024_wFilters";
// const TString my_sample = "hiforwardAll_2024rereco";

const TString suffix = "_noFilter";


void draw_header() 
{
    TLatex *cms = new TLatex();
    cms->SetNDC();
    cms->SetTextAlign(11);
    cms->SetTextSize(28);
    cms->DrawLatex(0.085, 0.92, "#bf{CMS} #it{Internal}");

    TLatex *data = new TLatex();
    data->SetNDC();
    data->SetTextAlign(31);
    data->SetTextSize(28);
    data->DrawLatex(0.965, 0.92, "PbPb 0.63 mb^{-1} (5.36 TeV)");
}

void drawEmax(TH1F *h_Emax, TH1F *h_Emax_cum, TString title,
              double Eth, double etamin, double etamax)
{
    TCanvas *c_Emax = new TCanvas(Form("c_Emax_%.3f_eta_%.3f_%s", etamin, etamax, title.Data()), "", 1200, 600);
    c_Emax->Divide(2,1);

    c_Emax->cd(1)->SetTopMargin(0.1);
    c_Emax->cd(2)->SetTopMargin(c_Emax->cd(1)->GetTopMargin());
    c_Emax->cd(1)->SetBottomMargin(0.15);
    c_Emax->cd(2)->SetBottomMargin(c_Emax->cd(1)->GetBottomMargin());
    c_Emax->cd(1)->SetLeftMargin(0.15);
    c_Emax->cd(1)->SetRightMargin(0.05);
    c_Emax->cd(2)->SetLeftMargin(0.15);
    c_Emax->cd(2)->SetRightMargin(0.05);

    c_Emax->cd(1);
    h_Emax->GetXaxis()->SetTitle("PF E^{max}");
    h_Emax->GetXaxis()->SetTitleOffset(1.2);
    h_Emax->GetYaxis()->SetTitle("Normalized distribution");
    h_Emax->GetXaxis()->SetRangeUser(0.,20.);
    h_Emax->GetYaxis()->SetRangeUser(1e-6,10.);
    h_Emax->Draw("hist");
    c_Emax->cd(1)->SetLogy();

    c_Emax->cd(2);
    h_Emax_cum->GetXaxis()->SetTitle(h_Emax->GetXaxis()->GetTitle());
    h_Emax_cum->GetYaxis()->SetTitle("Cumulative distribution");
    h_Emax_cum->GetXaxis()->SetTitleOffset(1.2);
    h_Emax_cum->GetXaxis()->SetRangeUser(0.,20.);
    h_Emax_cum->GetYaxis()->SetRangeUser(1e-6,10.);
    h_Emax_cum->Draw("hist");
    c_Emax->cd(2)->SetLogy();

    TLine *line = new TLine(Eth, 1e-6, Eth, 10.);
    line->Draw();

    TLatex *txt = new TLatex();
    txt->SetNDC();
    txt->SetTextAlign(31);
    txt->SetTextSize(24);
    txt->DrawLatex(0.9, 0.8, "HIEmptyBX");
    txt->DrawLatex(0.9, 0.7, Form("%.2f < #eta < %.2f", etamin, etamax));
    

    c_Emax->cd();
    draw_header();

    c_Emax->Print("plots/pf_distributions/emax/"+my_sample+suffix
                    +Form("_%s_%.2f_eta_%.2f.pdf", title.Data(), etamin, etamax));
}

void drawEth(TGraphErrors *gr_Eth, TString title)
{
    TCanvas *c_Eth = new TCanvas(title, "", 800, 600);

    c_Eth->SetTopMargin(0.1);
    c_Eth->SetBottomMargin(0.15);
    c_Eth->SetLeftMargin(0.09);
    c_Eth->SetRightMargin(0.03);

    gr_Eth->SetMarkerStyle(1);
    gr_Eth->SetMarkerColor(cmsBlue);
    gr_Eth->SetLineColor(cmsBlue);
    
    gr_Eth->Draw("AP");
    gr_Eth->GetXaxis()->SetTitle("#eta");
    gr_Eth->GetXaxis()->SetTitleOffset(1.2);
    gr_Eth->GetYaxis()->SetTitleOffset(1.2);
    gr_Eth->GetYaxis()->SetTitle("E^{th}");
    gr_Eth->GetYaxis()->SetRangeUser(0., 10.);
    gr_Eth->GetXaxis()->SetRangeUser(-6, 6);

    TLatex *txt = new TLatex();
    txt->SetNDC();
    txt->SetTextAlign(11);
    txt->SetTextSize(24);
    txt->DrawLatex(0.15, 0.8, "HIEmptyBX");
    txt->DrawLatex(0.15, 0.75, title);

    draw_header();
    
    c_Eth->Print("plots/pf_distributions/emax/"+my_sample+suffix+"_"+title+".pdf");
}

void draw_emax_distribution()
{
    gStyle->SetLegendTextSize(24);
    gStyle->SetLabelSize(24, "XYZ");
    gStyle->SetTitleSize(28, "XYZ");

    TFile *fin = new TFile("histos/"+my_sample+"_rapidity_gap_full"+suffix+".root"); // requires plot_rapidity_gap_full.C
    std::cout << "Opened file " << fin->GetName() << std::endl;
    TH2F *h_pf_Emax = (TH2F*) fin->Get("h_pf_Emax");
    TH2F *h_npf_Emax = (TH2F*) fin->Get("h_npf_Emax");
    TH2F *h_cpf_Emax = (TH2F*) fin->Get("h_cpf_Emax");

    for (auto h : {h_pf_Emax, h_npf_Emax, h_cpf_Emax}) {
        h->GetYaxis()->SetRange(2, h->GetNbinsY()); // remove bin for no PF
    }

    TH1F *h_Eth = (TH1F *) h_pf_Emax->ProjectionX("h_Eth");
    TH1F *h_n_Eth = (TH1F *) h_npf_Emax->ProjectionX("h_n_Eth");
    TH1F *h_c_Eth = (TH1F *) h_cpf_Emax->ProjectionX("h_c_Eth");

    TGraphErrors *gr_Eth = new TGraphErrors(h_pf_Emax->GetNbinsX()); // x=eta, y=Eth
    TGraphErrors *gr_n_Eth = new TGraphErrors(h_npf_Emax->GetNbinsX()); // x=eta, y=Eth
    TGraphErrors *gr_c_Eth = new TGraphErrors(h_cpf_Emax->GetNbinsX()); // x=eta, y=Eth

    for (int ibin_eta = 1; ibin_eta <= h_pf_Emax->GetNbinsX(); ibin_eta++) {
        TH1F *h_Emax = (TH1F *) h_pf_Emax->ProjectionY(Form("h_Emax_%d", ibin_eta), ibin_eta, ibin_eta);
        h_Emax->Scale(1/h_Emax->Integral());
        TH1F *h_Emax_cum = (TH1F *) h_Emax->GetCumulative(false);

        TH1F *h_n_Emax = (TH1F *) h_npf_Emax->ProjectionY(Form("h_n_Emax_%d", ibin_eta), ibin_eta, ibin_eta);
        h_n_Emax->Scale(1/h_n_Emax->Integral());
        TH1F *h_n_Emax_cum = (TH1F *) h_n_Emax->GetCumulative(false);

        TH1F *h_c_Emax = (TH1F *) h_cpf_Emax->ProjectionY(Form("h_c_Emax_%d", ibin_eta), ibin_eta, ibin_eta);
        h_c_Emax->Scale(1/h_c_Emax->Integral());
        TH1F *h_c_Emax_cum = (TH1F *) h_c_Emax->GetCumulative(false);

        // test: make my ecum
        // for (int i=1; i<=h_Emax->GetNbinsX(); i++) {
        //     double integral = h_Emax->Integral(i,h_Emax->GetNbinsX()+1);
        //     h_Emax_cum->SetBinContent(i, integral);
        // }

        double Eth = 0.;
        for (int ibin_E = 1; ibin_E <= h_Emax_cum->GetNbinsX(); ibin_E++) {
            if (h_Emax_cum->GetBinContent(ibin_E) > 0.01) continue;

            Eth = h_Emax_cum->GetXaxis()->GetBinLowEdge(ibin_E);
            break;
        }
        gr_Eth->SetPoint(ibin_eta-1, h_pf_Emax->GetXaxis()->GetBinCenter(ibin_eta), Eth);
        gr_Eth->SetPointError(ibin_eta-1, 0.5*h_pf_Emax->GetXaxis()->GetBinWidth(ibin_eta), 0.);
        h_Eth->SetBinContent(ibin_eta, Eth);

        double n_Eth = 0.;
        for (int ibin_E = 1; ibin_E <= h_n_Emax_cum->GetNbinsX(); ibin_E++) {
            if (h_n_Emax_cum->GetBinContent(ibin_E) > 0.01) continue;

            n_Eth = h_n_Emax_cum->GetXaxis()->GetBinLowEdge(ibin_E);
            break;
        }
        gr_n_Eth->SetPoint(ibin_eta-1, h_npf_Emax->GetXaxis()->GetBinCenter(ibin_eta), n_Eth);
        gr_n_Eth->SetPointError(ibin_eta-1, 0.5*h_npf_Emax->GetXaxis()->GetBinWidth(ibin_eta), 0.);
        h_n_Eth->SetBinContent(ibin_eta, n_Eth);

        double c_Eth = 0.;
        for (int ibin_E = 1; ibin_E <= h_c_Emax_cum->GetNbinsX(); ibin_E++) {
            if (h_c_Emax_cum->GetBinContent(ibin_E) > 0.01) continue;

            c_Eth = h_c_Emax_cum->GetXaxis()->GetBinLowEdge(ibin_E);
            break;
        }
        gr_c_Eth->SetPoint(ibin_eta-1, h_cpf_Emax->GetXaxis()->GetBinCenter(ibin_eta), c_Eth);
        gr_c_Eth->SetPointError(ibin_eta-1, 0.5*h_cpf_Emax->GetXaxis()->GetBinWidth(ibin_eta), 0.);
        h_c_Eth->SetBinContent(ibin_eta, c_Eth);

        if (kDrawEmax) {
            drawEmax(h_Emax, h_Emax_cum, "Emax", Eth, 
                     h_pf_Emax->GetXaxis()->GetBinLowEdge(ibin_eta),
                     h_pf_Emax->GetXaxis()->GetBinUpEdge(ibin_eta));

            drawEmax(h_n_Emax, h_n_Emax_cum, "n_Emax", n_Eth, 
                     h_npf_Emax->GetXaxis()->GetBinLowEdge(ibin_eta),
                     h_npf_Emax->GetXaxis()->GetBinUpEdge(ibin_eta));

            drawEmax(h_c_Emax, h_c_Emax_cum, "c_Emax", c_Eth, 
                     h_cpf_Emax->GetXaxis()->GetBinLowEdge(ibin_eta),
                     h_cpf_Emax->GetXaxis()->GetBinUpEdge(ibin_eta));
        }
    }

    if (kDrawEth) {
        drawEth(gr_Eth, "Emax");
        drawEth(gr_n_Eth, "neutral_Emax");
        drawEth(gr_c_Eth, "charged_Emax");
    }

    TFile *fout = new TFile("histos/"+my_sample+suffix+"_Eth.root","recreate");
    std::cout << "Created file " << fout->GetName() << std::endl;
    h_Eth->Write();
    h_n_Eth->Write();
    h_c_Eth->Write();
    fout->Close();
}
