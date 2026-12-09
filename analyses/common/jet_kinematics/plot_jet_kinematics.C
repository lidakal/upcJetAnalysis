#include "../tree.h"
#include "../bins.h"
void plot_jet_kinematics(TString fin="", TString fout="jet_kinematics.root") 
{
    std::cout << "Input file: " << fin << std::endl;
    std::cout << "Output file: " << fout << std::endl;

    tree t("ak4PFJetAnalyzer/t");
    if (fin != "") {
        t.Add(fin);
    } else {
        t.Add("/eos/user/l/lkalipol/GNucleus-QCD_Pthat10_5p36TeV_pythia8/crab_GNucleus-QCD_Pthat10-forest/261202_081306/0000/HiForestMiniAOD_1.root");
    }
    t.Init();

    TH1F *h_nref = new TH1F("h_nref", "x=nref", nnref_bins, nref_bins);
    TH3F *h_nref_pt1_pt2 = new TH3F("h_nref_pt1_pt2", "x=nref, y=pt1, z=pt2", nnref_bins, nref_bins, npt_bins, pt_bins, npt_bins, pt_bins);
    TH3F *h_nref_eta1_eta2 = new TH3F("h_nref_eta1_eta2", "x=nref, y=eta1, z=eta2", nnref_bins, nref_bins, neta_bins_s, eta_bins_s, neta_bins_s, eta_bins_s);
    TH3F *h_nref_pt_eta_lead = new TH3F("h_nref_pt_eta_lead", "x=nref, y=pt, z=eta (1st jet)", nnref_bins, nref_bins, npt_bins, pt_bins, neta_bins_s, eta_bins_s);
    TH3F *h_nref_pt_eta_sub = new TH3F("h_nref_pt_eta_sub", "x=nref, y=pt, z=eta (2nd jet)", nnref_bins, nref_bins, npt_bins, pt_bins, neta_bins_s, eta_bins_s);
    TH3F *h_nref_pt_eta_third = new TH3F("h_nref_pt_eta_third", "x=nref, y=pt, z=eta (3rd jet)", nnref_bins, nref_bins, npt_bins, pt_bins, neta_bins_s, eta_bins_s);
    TH3F *h_pt_lead_sub_third = new TH3F("h_pt_lead_sub_third", "x=lead pt, y=sub pt, z=3rd pt", npt_bins, pt_bins, npt_bins, pt_bins, npt_bins, pt_bins);
    TH3F *h_dijet_y_pt_balance_pt_third = new TH3F("h_dijet_y_pt_balance_pt_third", "x=dijet y, y=(lead pt + sub pt)/2, z=3rd pt", neta_bins, eta_bins, npt_bins, pt_bins, npt_bins, pt_bins);
    TH3F *h_dijet_y_dijet_pt_pt_third = new TH3F("h_dijet_y_dijet_pt_pt_third", "x=dijet y, y=dijet pt, z=3rd pt", neta_bins, eta_bins, npt_bins, pt_bins, npt_bins, pt_bins);

    TLorentzVector jet1, jet2;
    for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if (ient % 100000 == 0) 
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        // if (ient < 100000) continue;
        // if (ient > 10000) break;

        t.GetEntry(ient); 

        // hlt, zdc, dijet, add. activity, rapidity gap selections
        if (!t.passFilter(ient, true, true, true, false, false)) continue;
        double weight = t.weight;
        
        h_nref->Fill(t.nref, weight);

        if  (t.nref<1) continue;

        h_nref_pt_eta_lead->Fill(t.nref, t.jtpt[0], t.jteta[0], weight);

        if (t.nref<2) continue;

        h_nref_pt_eta_sub->Fill(t.nref, t.jtpt[1], t.jteta[1], weight);
        h_nref_pt1_pt2->Fill(t.nref, t.jtpt[0], t.jtpt[1], weight);
        h_nref_eta1_eta2->Fill(t.nref, t.jteta[0], t.jteta[1], weight);

        if (t.nref<3) {
            // do not skip so we keep count
            t.jtpt[2] = 0.;
            t.jteta[2] = -999.;
        }  

        h_nref_pt_eta_third->Fill(t.nref, t.jtpt[2], t.jteta[2], weight);
        h_pt_lead_sub_third->Fill(t.jtpt[0], t.jtpt[1], t.jtpt[2], weight);

        jet1.SetPtEtaPhiM(t.jtpt[0], t.jteta[0], t.jtphi[0], t.jtm[0]);
        jet2.SetPtEtaPhiM(t.jtpt[1], t.jteta[1], t.jtphi[1], t.jtm[1]);
        double dijetY = (jet1+jet2).Rapidity();
        double dijetPt = (jet1+jet2).Pt();

        h_dijet_y_pt_balance_pt_third->Fill(dijetY, 0.5*(t.jtpt[0]+t.jtpt[1]), t.jtpt[2], weight);
        h_dijet_y_dijet_pt_pt_third->Fill(dijetY, dijetPt, t.jtpt[2], weight);
    }

    t.EntryCount();

    TFile *f = new TFile(fout, "recreate");
    for (auto h : {
        h_nref
    }) {
        h->Write();
    }
    for (auto h : {
        h_nref_pt1_pt2, h_nref_eta1_eta2,
        h_nref_pt_eta_lead,
        h_nref_pt_eta_sub,
        h_nref_pt_eta_third,
        h_pt_lead_sub_third,
        h_dijet_y_pt_balance_pt_third,
        h_dijet_y_dijet_pt_pt_third
    }) {
        h->Write();
    }
    f->Close();
    delete f;
}