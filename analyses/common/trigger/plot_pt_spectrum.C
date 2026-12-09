#include "../tree.h"

void plot_pt_spectrum(TString fin="", TString fout="pt_spectrum.root") 
{
    std::cout << "Input file: " << fin << std::endl;
    std::cout << "Output file: " << fout << std::endl;

    tree t("ak4PFJetAnalyzer/t");
    if (fin != "") {
        t.Add(fin);
    } else {
        // t.Add("/eos/user/l/lkalipol/HIZeroBias0/crab_HIZeroBias0_HIRun2023A_14Feb2025_v1_ZDCjson-forest_byLS/261120_071137/0000/HiForestMiniAOD_1*.root");
        // t.Add("/eos/user/l/lkalipol/HIZeroBias0/crab_HIZeroBias0_HIRun2023A-16Jan2024-v1_ZDCjson-forest_byLS/261201_134711/0000/HiForestMiniAOD_1*.root");
        t.Add("/eos/cms/store/group/phys_heavyions/lkalipol/UPC/HIForward0/crab_HIForward0_HIRun2023A-16Jan2024-v1_ZDCjson-forest_byLS/261204_085137/0000/HiForestMiniAOD_1*.root");
    }
    t.Init();

    // trigger maps -- only vs jet28 is useful for PS calculation
    TH2F *h_trigger_jet8_vs_jet28 = new TH2F("h_trigger_jet8_vs_jet28", "jet8 vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_jet12_vs_jet28 = new TH2F("h_trigger_jet12_vs_jet28", "jet12 vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_jet16_vs_jet28 = new TH2F("h_trigger_jet16_vs_jet28", "jet16 vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_jet20_vs_jet28 = new TH2F("h_trigger_jet20_vs_jet28", "jet20 vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_jet24_vs_jet28 = new TH2F("h_trigger_jet24_vs_jet28", "jet24 vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_NotMB_vs_jet28 = new TH2F("h_trigger_NotMB_vs_jet28", "NotMB vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_ZeroBias_vs_jet28 = new TH2F("h_trigger_ZeroBias_vs_jet28", "ZeroBias vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_ZeroBias_HighRateRAW_vs_jet28 = new TH2F("h_trigger_ZeroBias_HighRateRAW_vs_jet28", "ZeroBias_HighRateRAW vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_UPC_ZeroBias_vs_jet28 = new TH2F("h_trigger_UPC_ZeroBias_vs_jet28", "UPC_ZeroBias vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_UPC_ZeroBias_PixelTrack_vs_jet28 = new TH2F("h_trigger_UPC_ZeroBias_PixelTrack_vs_jet28", "UPC_ZeroBias_PixelTrack vs jet28", 2, 0, 2, 2, 0, 2);
    TH2F *h_trigger_UPC_ZeroBias_PixelTrack_LowPt_vs_jet28 = new TH2F("h_trigger_UPC_ZeroBias_PixelTrack_LowPt_vs_jet28", "UPC_ZeroBias_PixelTrack_LowPt vs jet28", 2, 0, 2, 2, 0, 2);

    
    // per-event prescales
    TH1F *h_hlt_prescale_jet8 = new TH1F("h_hlt_prescale_jet8", "HLT prescale jet8", 100, 0, 50);
    TH1F *h_hlt_prescale_jet12 = new TH1F("h_hlt_prescale_jet12", "HLT prescale jet12", 100, 0, 50);
    TH1F *h_hlt_prescale_jet16 = new TH1F("h_hlt_prescale_jet16", "HLT prescale jet16", 100, 0, 50);
    TH1F *h_hlt_prescale_jet20 = new TH1F("h_hlt_prescale_jet20", "HLT prescale jet20", 100, 0, 50);
    TH1F *h_hlt_prescale_jet24 = new TH1F("h_hlt_prescale_jet24", "HLT prescale jet24", 100, 0, 50);
    TH1F *h_hlt_prescale_jet28 = new TH1F("h_hlt_prescale_jet28", "HLT prescale jet28", 100, 0, 50);

    TH1F *h_l1_prescale_jet8 = new TH1F("h_l1_prescale_jet8", "L1 prescale jet8", 50, 0, 50);
    TH1F *h_l1_prescale_jet12 = new TH1F("h_l1_prescale_jet12", "L1 prescale jet12", 50, 0, 50);
    TH1F *h_l1_prescale_jet16 = new TH1F("h_l1_prescale_jet16", "L1 prescale jet16", 50, 0, 50);
    TH1F *h_l1_prescale_jet20 = new TH1F("h_l1_prescale_jet20", "L1 prescale jet20", 50, 0, 50);
    TH1F *h_l1_prescale_jet24 = new TH1F("h_l1_prescale_jet24", "L1 prescale jet24", 50, 0, 50);
    TH1F *h_l1_prescale_jet28 = new TH1F("h_l1_prescale_jet28", "L1 prescale jet28", 50, 0, 50);
    TH1F *h_l1_prescale_NotMB = new TH1F("h_l1_prescale_NotMB", "L1 prescale NotMB", 50, 0, 50);

    // lead pt without exclusivity selections
    TH1F *h_lead_pt_jet8 = new TH1F("h_lead_pt_jet8", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_jet12 = new TH1F("h_lead_pt_jet12", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_jet16 = new TH1F("h_lead_pt_jet16", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_jet20 = new TH1F("h_lead_pt_jet20", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_jet24 = new TH1F("h_lead_pt_jet24", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_jet28 = new TH1F("h_lead_pt_jet28", "jet pt spectrum", 200, 0, 200);

    TH1F *h_lead_pt_NotMB = new TH1F("h_lead_pt_NotMB", "jet pt spectrum", 200, 0, 200);

    TH1F *h_lead_pt_ZeroBias = new TH1F("h_lead_pt_ZeroBias", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_ZeroBias_HighRateRAW = new TH1F("h_lead_pt_ZeroBias_HighRateRAW", "jet pt spectrum", 200, 0, 200);

    TH1F *h_lead_pt_UPC_ZeroBias = new TH1F("h_lead_pt_UPC_ZeroBias", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_UPC_ZeroBias_PixelTrack = new TH1F("h_lead_pt_UPC_ZeroBias_PixelTrack", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_UPC_ZeroBias_PixelTrack_LowPt = new TH1F("h_lead_pt_UPC_ZeroBias_PixelTrack_LowPt", "jet pt spectrum", 200, 0, 200);
    TH1F *h_lead_pt_UPC_ZeroBias_OR = new TH1F("h_lead_pt_UPC_ZeroBias_OR", "jet pt spectrum", 200, 0, 200);
    
    TH1F *h_lead_pt_ZeroBias_L1 = new TH1F("h_lead_pt_ZeroBias_L1", "jet pt spectrum", 200, 0, 200);

    // lead pt with exclusivity selections -- other combinations don't work because only jet28 is unprescaled
    TH1F* h_lead_pt_jet24not28 = new TH1F("h_lead_pt_jet24not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet20not28 = new TH1F("h_lead_pt_jet20not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet16not28 = new TH1F("h_lead_pt_jet16not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet12not28 = new TH1F("h_lead_pt_jet12not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet8not28 = new TH1F("h_lead_pt_jet8not28", "jet pt spectrum", 200, 0, 200);

    TH1F* h_lead_pt_jet20not24not28 = new TH1F("h_lead_pt_jet20not24not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet16not20not24not28 = new TH1F("h_lead_pt_jet16not20not24not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet12not16not20not24not28 = new TH1F("h_lead_pt_jet12not16not20not24not28", "jet pt spectrum", 200, 0, 200);
    TH1F* h_lead_pt_jet8not12not16not20not24not28 = new TH1F("h_lead_pt_jet8not12not16not20not24not28", "jet pt spectrum", 200, 0, 200);

    TH1F* h_lead_pt_jet8not16not20not24not28 = new TH1F("h_lead_pt_jet8not16not20not24not28", "jet pt spectrum", 200, 0, 200);

    TH1F* h_lead_pt_NotMBnotJet28 = new TH1F("h_lead_pt_NotMBnotJet28", "jet pt spectrum", 200, 0, 200);
    
     for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if(ient < 2143) continue;
        if (ient % 1000000 == 0) 
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        // if (ient < 100000) continue;
        // if (ient > 1000000) break;

        t.GetEntry(ient); 

        // fill trigger histograms
        h_trigger_jet8_vs_jet28->Fill(t.HLT_SingleJet8_NotMBHF2AND, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_jet12_vs_jet28->Fill(t.HLT_SingleJet12_NotMBHF2AND, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_jet16_vs_jet28->Fill(t.HLT_SingleJet16_NotMBHF2AND, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_jet20_vs_jet28->Fill(t.HLT_SingleJet20_NotMBHF2AND, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_jet24_vs_jet28->Fill(t.HLT_SingleJet24_NotMBHF2AND, t.HLT_SingleJet28_NotMBHF2AND);

        h_trigger_NotMB_vs_jet28->Fill(t.HLT_NotMBHF2AND, t.HLT_SingleJet28_NotMBHF2AND);

        h_trigger_ZeroBias_vs_jet28->Fill(t.HLT_ZeroBias, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_ZeroBias_HighRateRAW_vs_jet28->Fill(t.HLT_ZeroBias_HighRateRAW, t.HLT_SingleJet28_NotMBHF2AND);

        h_trigger_UPC_ZeroBias_vs_jet28->Fill(t.HLT_UPC_ZeroBias, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_UPC_ZeroBias_PixelTrack_vs_jet28->Fill(t.HLT_UPC_ZeroBias_PixelTrack, t.HLT_SingleJet28_NotMBHF2AND);
        h_trigger_UPC_ZeroBias_PixelTrack_LowPt_vs_jet28->Fill(t.HLT_UPC_ZeroBias_PixelTrack_LowPt, t.HLT_SingleJet28_NotMBHF2AND);

        // fill prescale histograms
        h_hlt_prescale_jet8->Fill(t.HLT_SingleJet8_NotMBHF2AND_presc_num / (double)t.HLT_SingleJet8_NotMBHF2AND_presc_denom);
        h_hlt_prescale_jet12->Fill(t.HLT_SingleJet12_NotMBHF2AND_presc_num / (double)t.HLT_SingleJet12_NotMBHF2AND_presc_denom);
        h_hlt_prescale_jet16->Fill(t.HLT_SingleJet16_NotMBHF2AND_presc_num / (double)t.HLT_SingleJet16_NotMBHF2AND_presc_denom);
        h_hlt_prescale_jet20->Fill(t.HLT_SingleJet20_NotMBHF2AND_presc_num / (double)t.HLT_SingleJet20_NotMBHF2AND_presc_denom);
        h_hlt_prescale_jet24->Fill(t.HLT_SingleJet24_NotMBHF2AND_presc_num / (double)t.HLT_SingleJet24_NotMBHF2AND_presc_denom);
        h_hlt_prescale_jet28->Fill(t.HLT_SingleJet28_NotMBHF2AND_presc_num / (double)t.HLT_SingleJet28_NotMBHF2AND_presc_denom);

        h_l1_prescale_jet8->Fill(t.L1_SingleJet8_NotMBHF2AND_prescl);
        h_l1_prescale_jet12->Fill(t.L1_SingleJet12_NotMBHF2AND_prescl);
        h_l1_prescale_jet16->Fill(t.L1_SingleJet16_NotMBHF2AND_prescl);
        h_l1_prescale_jet20->Fill(t.L1_SingleJet20_NotMBHF2AND_prescl);
        h_l1_prescale_jet24->Fill(t.L1_SingleJet24_NotMBHF2AND_prescl);
        h_l1_prescale_jet28->Fill(t.L1_SingleJet28_NotMBHF2AND_prescl);
        h_l1_prescale_NotMB->Fill(t.L1_NotMBHF2AND_prescl);

        // skip events without jets for pt spectrum
        if (t.nref < 1) continue;
        if (!t.passJetID(t.jteta[0], 
                t.jtPfCHM[0], t.jtPfNHM[0], t.jtPfCEM[0], t.jtPfNEM[0], t.jtPfMUM[0], 
                t.jtPfCHF[0], t.jtPfNHF[0], t.jtPfCEF[0], t.jtPfNEF[0], t.jtPfMUF[0])
            ) continue;
        if (!t.passVetoMap(t.jteta[0], t.jtphi[0])) continue;

        double lead_pt = t.rawpt[0];
        // double lead_pt = t.jtpt[0];

        // fill leading jet pt spectrum without exclusivity selections
        if (t.HLT_SingleJet8_NotMBHF2AND==1) h_lead_pt_jet8->Fill(lead_pt);
        if (t.HLT_SingleJet12_NotMBHF2AND==1) h_lead_pt_jet12->Fill(lead_pt);
        if (t.HLT_SingleJet16_NotMBHF2AND==1) h_lead_pt_jet16->Fill(lead_pt);
        if (t.HLT_SingleJet20_NotMBHF2AND==1) h_lead_pt_jet20->Fill(lead_pt);
        if (t.HLT_SingleJet24_NotMBHF2AND==1) h_lead_pt_jet24->Fill(lead_pt);

        if (t.HLT_NotMBHF2AND==1) h_lead_pt_NotMB->Fill(lead_pt);

        if (t.HLT_ZeroBias==1) h_lead_pt_ZeroBias->Fill(lead_pt);
        if (t.HLT_ZeroBias_HighRateRAW==1) h_lead_pt_ZeroBias_HighRateRAW->Fill(lead_pt);

        if (t.HLT_UPC_ZeroBias==1) h_lead_pt_UPC_ZeroBias->Fill(lead_pt);
        if (t.HLT_UPC_ZeroBias_PixelTrack==1) h_lead_pt_UPC_ZeroBias_PixelTrack->Fill(lead_pt);
        if (t.HLT_UPC_ZeroBias_PixelTrack_LowPt==1) h_lead_pt_UPC_ZeroBias_PixelTrack_LowPt->Fill(lead_pt);
        if (t.HLT_UPC_ZeroBias==1 || t.HLT_UPC_ZeroBias_PixelTrack==1 || t.HLT_UPC_ZeroBias_PixelTrack_LowPt==1) 
            h_lead_pt_UPC_ZeroBias_OR->Fill(lead_pt);
        
        if (t.L1_ZeroBias==1) h_lead_pt_ZeroBias_L1->Fill(lead_pt);

        // fill leading jet pt spectrum with exclusivity selections
        if (t.HLT_SingleJet28_NotMBHF2AND==1) h_lead_pt_jet28->Fill(lead_pt);    
        else if (t.HLT_SingleJet24_NotMBHF2AND==1) h_lead_pt_jet24not28->Fill(lead_pt);        
        else if (t.HLT_SingleJet20_NotMBHF2AND==1) h_lead_pt_jet20not24not28->Fill(lead_pt);        
        else if (t.HLT_SingleJet16_NotMBHF2AND==1) h_lead_pt_jet16not20not24not28->Fill(lead_pt);
        else if (t.HLT_SingleJet12_NotMBHF2AND==1) h_lead_pt_jet12not16not20not24not28->Fill(lead_pt);
        else if (t.HLT_SingleJet8_NotMBHF2AND==1) h_lead_pt_jet8not12not16not20not24not28->Fill(lead_pt);

        if (t.HLT_SingleJet8_NotMBHF2AND==1 && t.HLT_SingleJet28_NotMBHF2AND==0) h_lead_pt_jet8not28->Fill(lead_pt);
        if (t.HLT_SingleJet12_NotMBHF2AND==1 && t.HLT_SingleJet28_NotMBHF2AND==0) h_lead_pt_jet12not28->Fill(lead_pt);
        if (t.HLT_SingleJet16_NotMBHF2AND==1 && t.HLT_SingleJet28_NotMBHF2AND==0) h_lead_pt_jet16not28->Fill(lead_pt);
        if (t.HLT_SingleJet20_NotMBHF2AND==1 && t.HLT_SingleJet28_NotMBHF2AND==0) h_lead_pt_jet20not28->Fill(lead_pt);
        if (t.HLT_NotMBHF2AND==1 && t.HLT_SingleJet28_NotMBHF2AND==0) h_lead_pt_NotMBnotJet28->Fill(lead_pt);

        if (    (t.HLT_SingleJet8_NotMBHF2AND==1)
             && (t.HLT_SingleJet16_NotMBHF2AND==0)
             && (t.HLT_SingleJet20_NotMBHF2AND==0)
             && (t.HLT_SingleJet24_NotMBHF2AND==0)
             && (t.HLT_SingleJet28_NotMBHF2AND==0)
            ) 
            h_lead_pt_jet8not16not20not24not28->Fill(lead_pt);
    }

    TFile *f = new TFile(fout, "recreate");
    for (auto h : {
        h_trigger_jet8_vs_jet28, h_trigger_jet12_vs_jet28, 
        h_trigger_jet16_vs_jet28, h_trigger_jet20_vs_jet28,
        h_trigger_jet24_vs_jet28,

        h_trigger_NotMB_vs_jet28,

        h_trigger_ZeroBias_vs_jet28, h_trigger_ZeroBias_HighRateRAW_vs_jet28,
        h_trigger_UPC_ZeroBias_vs_jet28, h_trigger_UPC_ZeroBias_PixelTrack_vs_jet28, h_trigger_UPC_ZeroBias_PixelTrack_LowPt_vs_jet28, 
    }) {
        h->Write();
    }
    for (auto h : {
        h_hlt_prescale_jet8, h_hlt_prescale_jet12, 
        h_hlt_prescale_jet16, h_hlt_prescale_jet20,
        h_hlt_prescale_jet24, h_hlt_prescale_jet28,
        h_l1_prescale_jet8, h_l1_prescale_jet12, 
        h_l1_prescale_jet16, h_l1_prescale_jet20,
        h_l1_prescale_jet24, h_l1_prescale_jet28,
        h_l1_prescale_NotMB
    }) {
        h->Write();
    }
    for (auto h : {
        h_lead_pt_jet8, h_lead_pt_jet12, 
        h_lead_pt_jet16, h_lead_pt_jet20, 
        h_lead_pt_jet24, h_lead_pt_jet28, 

        h_lead_pt_NotMB,

        h_lead_pt_ZeroBias, h_lead_pt_ZeroBias_HighRateRAW, 
        
        h_lead_pt_UPC_ZeroBias, h_lead_pt_UPC_ZeroBias_PixelTrack, h_lead_pt_UPC_ZeroBias_PixelTrack_LowPt, 
        h_lead_pt_UPC_ZeroBias_OR,

        h_lead_pt_ZeroBias_L1,

        h_lead_pt_jet24not28, h_lead_pt_jet20not28, h_lead_pt_jet16not28, 
        h_lead_pt_jet12not28, h_lead_pt_jet8not28,
        h_lead_pt_NotMBnotJet28,
        h_lead_pt_jet20not24not28, h_lead_pt_jet16not20not24not28, 
        h_lead_pt_jet12not16not20not24not28, h_lead_pt_jet8not12not16not20not24not28,
        h_lead_pt_jet8not16not20not24not28,
    }) {
        h->Write();
    }
    f->Close();
}