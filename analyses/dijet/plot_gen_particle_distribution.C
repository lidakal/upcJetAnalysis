#include "../common/tree.h"
#include "../common/bins.h"

// ----------------------- //
//
//  Detector geometry (signed eta regions)
//  HF-  : [-5.0, -3.0)    HF+  : [ 3.0, 5.0]
//  EC2- : [-3.0, -2.5)    EC2+ : [ 2.5, 3.0)
//  EC1- : [-2.5, -1.3)    EC1+ : [ 1.3, 2.5)
//  BB-  : [-1.3,  0.0)    BB+  : [ 0.0, 1.3)
//
//  Rapidity gaps (measured towards the detector edge at |eta| = 5)
//  All PF candidates in the detector are considered (no jet-based
//  etaMin/etaMax). A candidate counts only if its energy passes the
//  noise threshold of the region it falls in.
//
//  rapgap_right = 5 - eta(rightmost PF candidate passing threshold)
//  rapgap_left  = 5 + eta(leftmost  PF candidate passing threshold)
//  If no candidate passes on a side, that gap is the full 5 units.
//
// ----------------------- //

void loadEThresholds(TH1F *&h, TH1F *&h_n, TH1F *&h_c, TString sample="hiemptybx_16Jan2024", TString suffix="_noFilter")
{
    TString fname = "histos/"+sample+suffix+"_Eth.root";
    TFile *f = TFile::Open(fname);
    if (!f || f->IsZombie()) {
        std::cerr << "ERROR: cannot open " << fname << std::endl;
        return;
    }
    std::cout << "Loaded " << fname << std::endl;

    TString hname1 = "h_Eth";
    TH1F *tmp1 = (TH1F *) f->Get(hname1);
    if (!tmp1) {
        std::cerr << "ERROR: " << hname1 << " missing in " << fname << std::endl;
        f->Close();
        return;
    }

    TString hname2 = "h_c_Eth";
    TH1F *tmp2 = (TH1F *) f->Get(hname2);
    if (!tmp2) {
        std::cerr << "ERROR: " << hname2 << " missing in " << fname << std::endl;
        f->Close();
        return;
    }

    TString hname3 = "h_n_Eth";
    TH1F *tmp3 = (TH1F *) f->Get(hname3);

    if (!tmp3) {
        std::cerr << "ERROR: " << hname3 << " missing in " << fname << std::endl;
        f->Close();
        return;
    }

    h = (TH1F *) tmp1->Clone(hname1+"_clone");
    h_c = (TH1F *) tmp2->Clone(hname2+"_clone_c");
    h_n = (TH1F *) tmp3->Clone(hname3+"_clone_n");

    h->SetDirectory(0); // detach from the file so it can be closed
    h_n->SetDirectory(0); // detach from the file so it can be closed
    h_c->SetDirectory(0); // detach from the file so it can be closed
    f->Close();
} 

// Noise threshold on the PF candidate energy as a function of (signed) eta.
double pfEThreshold(TH1F *h, double eta)
{
    int ibin = h->GetXaxis()->FindBin(eta);
    double Eth = h->GetBinContent(ibin);
    return Eth;
}

void plot_gen_particle_distribution(TString fin="", TString fout="gen_particles.root")
{
    std::cout << "Input file: " << fin << std::endl;
    std::cout << "Output file: " << fout << std::endl;

    tree t("ak4PFJetAnalyzer/t");
if (fin != "") {
        t.Add(fin);
    } else {
        // fin = "/eos/user/l/lkalipol/HIEmptyBX/crab_HIEmptyBX_HIRun2023A-16Jan2024-v1_ZDCjson_noFilters-forest_byLS_v2/261202_080220/0000/HiForestMiniAOD_1*.root";
        // fin = "/eos/user/l/lkalipol/GNucleus-QCD_Pthat10_5p36TeV_pythia8/crab_GNucleus-QCD_Pthat10-forest/261202_081306/0000/HiForestMiniAOD_1.root";
        // fin = "/eos/user/l/lkalipol/HIEmptyBX/crab_HIEmptyBX_HIRun2023A_14Feb2025_v1_ZDCjson_noFilters-forest_byLS_v2/261204_051537/0000/HiForestMiniAOD_1*.root";
        // fin = "root://cluster142.knu.ac.kr//store/user/lkalipol//GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2/crab_GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2-FOREST-132X/261116_082739/0000/HiForestMiniAOD_*.root";
        fin = "/eos/cms/store/group/phys_heavyions/lkalipol/UPC/GNucleus-QCD_Pthat10_5p36TeV_pythia8/crab_GNucleus-QCD_Pthat10-forest_v2/261207_084504/0000/HiForestMiniAOD_12*.root";
        t.Add(fin);
    }
    t.Init();

    TH1F *h_a_Eth=nullptr, *h_n_Eth=nullptr, *h_c_Eth=nullptr;
    loadEThresholds(h_a_Eth, h_n_Eth, h_c_Eth);

    // -------------- INCLUSIVE PF DISTRIBUTION HISTOGRAMS

    // x = pf eta, y = pf phi, z = pf E
    TH3F *h_pf_E = new TH3F("h_pf_E",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt
    TH3F *h_pf_pt = new TH3F("h_pf_pt",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // x = pf eta, y = pf phi, z = pf E, E>Ethr per region
    TH3F *h_pf_E_Ethr = new TH3F("h_pf_E_Ethr",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt, E>Ethr per region
    TH3F *h_pf_pt_Ethr = new TH3F("h_pf_pt_Ethr",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // -------------- NEUTRAL PF DISTRIBUTION HISTOGRAMS

    // x = pf eta, y = pf phi, z = pf E
    TH3F *h_npf_E = new TH3F("h_npf_E",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt
    TH3F *h_npf_pt = new TH3F("h_npf_pt",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // x = pf eta, y = pf phi, z = pf E, E>Ethr per region
    TH3F *h_npf_E_Ethr = new TH3F("h_npf_E_Ethr",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt, E>Ethr per region
    TH3F *h_npf_pt_Ethr = new TH3F("h_npf_pt_Ethr",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // -------------- CHARGED PF DISTRIBUTION HISTOGRAMS

    // x = pf eta, y = pf phi, z = pf E
    TH3F *h_cpf_E = new TH3F("h_cpf_E",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt
    TH3F *h_cpf_pt = new TH3F("h_cpf_pt",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // x = pf eta, y = pf phi, z = pf E, E>Ethr per region
    TH3F *h_cpf_E_Ethr = new TH3F("h_cpf_E_Ethr",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt, E>Ethr per region
    TH3F *h_cpf_pt_Ethr = new TH3F("h_cpf_pt_Ethr",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // x = pf eta, y = pf phi, z = pf E, pT>pTthr per region
    TH3F *h_cpf_E_pTthr = new TH3F("h_cpf_E_pTthr",
        "x=eta, y=phi, z=E",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, nE_bins, E_bins);

    // x = pf eta, y = pf phi, z = pf pt, pT>pTthr per region
    TH3F *h_cpf_pt_pTthr = new TH3F("h_cpf_pt_pTthr",
        "x=eta, y=phi, z=pt",
        neta_bins_s, eta_bins_s, nphi_bins, phi_bins, npt_bins, pt_bins);

    // -------------- EMAX HISTOGRAMS

    // x = pf eta, y = pf phi, z = Emax (one entry per event)
    TH2F *h_pf_Emax = new TH2F("h_pf_Emax",
        "x=eta, y=Emax",
        neta_bins_pf, eta_bins_pf, nE_bins, E_bins);

    TH2F *h_npf_Emax = new TH2F("h_npf_Emax",
        "x=eta, y=Emax",
        neta_bins_pf, eta_bins_pf, nE_bins, E_bins);

    TH2F *h_cpf_Emax = new TH2F("h_cpf_Emax",
        "x=eta, y=Emax",
        neta_bins_pf, eta_bins_pf, nE_bins, E_bins);

    // -------------- RAPIDITY GAP HISTOGRAMS

    // x = dijet y, y = right rapgap, z = left rapgap
    TH3F *h_y_vs_rapgap_rl = new TH3F("h_y_vs_rapgap_rl",
        "x=y, y=deta_right, z=deta_left",
        neta_bins_s, eta_bins_s, ndeta_bins, deta_bins, ndeta_bins, deta_bins);

    // x = dijet y, y = smaller rapgap, z = larger rapgap
    TH3F *h_y_vs_rapgap_sl = new TH3F("h_y_vs_rapgap_sl",
        "x=y, y=deta_smaller, z=deta_larger",
        neta_bins_s, eta_bins_s, ndeta_bins, deta_bins, ndeta_bins, deta_bins);

    // same, but using the *second* rightmost / leftmost candidates
    // x = dijet y, y = right rapgap (2nd), z = left rapgap (2nd)
    TH3F *h_y_vs_rapgap2_rl = new TH3F("h_y_vs_rapgap2_rl",
        "x=y, y=deta_right_2nd, z=deta_left_2nd",
        neta_bins_s, eta_bins_s, ndeta_bins, deta_bins, ndeta_bins, deta_bins);

    // x = dijet y, y = smaller rapgap (2nd), z = larger rapgap (2nd)
    TH3F *h_y_vs_rapgap2_sl = new TH3F("h_y_vs_rapgap2_sl",
        "x=y, y=deta_smaller_2nd, z=deta_larger_2nd",
        neta_bins_s, eta_bins_s, ndeta_bins, deta_bins, ndeta_bins, deta_bins);

    const double etaEdge = 5.0;

    TLorentzVector jet1, jet2;
    double dijetY;
    for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if (ient % 1000000 == 0)
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        t.GetEntry(ient);

        // hlt, zdc, dijet, add. activity, rapidity gap selections
        if (!t.passFilterRef(ient, true, true, false, false, false)) continue;
        // if (!(t.HLT_HIL1NotBptxOR==1)) continue; // EBX events
        double weight = t.weight;

        // per-event pf E histograms for Emax calculation
        TH2F *h_pf_E_ient = new TH2F(Form("h_pf_E_%lld", ient),
        "x=eta, y=E",
        neta_bins_pf, eta_bins_pf, nE_bins, E_bins);

        TH2F *h_npf_E_ient = new TH2F(Form("h_npf_E_%lld", ient),
        "x=eta, y=E",
        neta_bins_pf, eta_bins_pf, nE_bins, E_bins);

        TH2F *h_cpf_E_ient = new TH2F(Form("h_cpf_E_%lld", ient),
        "x=eta, y=E",
        neta_bins_pf, eta_bins_pf, nE_bins, E_bins);

        // rightmost / leftmost PF candidates above the noise threshold for rapidity gap
        int imax_right = -1;  // largest eta
        int imax_left  = -1;  // smallest eta
        int imax_right2 = -1; // second largest eta
        int imax_left2  = -1; // second smallest eta

        for (int i=0; i<t.mult; i++) {
            double pfeta = t.genEta->at(i);
            double pfphi = t.genPhi->at(i);
            double pfpt  = t.genPt->at(i);
            int    pfid =  t.genId->at(i);
            bool   pfch   = (std::abs(t.genChg->at(i)) > 0);

            double pfm = 0.;
            if (std::abs(pfid) == 211) pfm = 0.13957; // pi
            else if (std::abs(pfid) == 321) pfm = 0.49367; // K
            else if (std::abs(pfid) == 2212) pfm = 0.93827; // p
            double pfe = std::sqrt(pfpt*pfpt*std::cosh(pfeta)*std::cosh(pfeta) + pfm*pfm);

            TH1F *h_Eth = h_a_Eth; 

            h_pf_E->Fill(pfeta, pfphi, pfe, weight);
            h_pf_pt->Fill(pfeta, pfphi, pfpt, weight);
            h_pf_E_ient->Fill(pfeta, pfe); // don't need the weight, all from the same event

            if (pfch) {
                h_cpf_E->Fill(pfeta, pfphi, pfe, weight);
                h_cpf_pt->Fill(pfeta, pfphi, pfpt, weight);
                h_cpf_E_ient->Fill(pfeta, pfe); // don't need the weight, all from the same event
                h_Eth = h_c_Eth;
            } else {
                h_npf_E->Fill(pfeta, pfphi, pfe, weight);
                h_npf_pt->Fill(pfeta, pfphi, pfpt, weight);
                h_npf_E_ient->Fill(pfeta, pfe); // don't need the weight, all from the same event
                h_Eth = h_n_Eth;
            }  

            // pt cut (charge-particle only)
            if (pfch && (pfpt > 0.5)) {
                h_cpf_E_pTthr->Fill(pfeta, pfphi, pfe, weight);
                h_cpf_pt_pTthr->Fill(pfeta, pfphi, pfpt, weight);                
            }

            // noise cut (region-dependent, signed eta)
            // if (pfch && (pfe < pfEThreshold(h_c_Eth, pfeta))) continue;
            if (pfch && (pfpt < 0.5)) continue;
            if (!pfch && (pfe < pfEThreshold(h_n_Eth, pfeta))) continue;
            // if (pfpt < 1.0) continue; // temporary, for testing

            // additional cut for spikes
            if (!pfch && (std::abs(pfeta)>1.2) && (std::abs(pfeta)<1.5) && (pfe < 7.)) continue;
            if (!pfch && (std::abs(pfeta)>2.3) && (std::abs(pfeta)<3) && (pfe < 10.)) continue;

            h_pf_E_Ethr->Fill(pfeta, pfphi, pfe, weight);
            h_pf_pt_Ethr->Fill(pfeta, pfphi, pfpt, weight);

            if (pfch) {
                h_cpf_E_Ethr->Fill(pfeta, pfphi, pfe, weight);
                h_cpf_pt_Ethr->Fill(pfeta, pfphi, pfpt, weight);
            } else {
                h_npf_E_Ethr->Fill(pfeta, pfphi, pfe, weight);
                h_npf_pt_Ethr->Fill(pfeta, pfphi, pfpt, weight);
            }

            // right: keep top two largest eta
            if (imax_right < 0 || pfeta > t.genEta->at(imax_right)) {
                imax_right2 = imax_right;
                imax_right  = i;
            } else if (imax_right2 < 0 || pfeta > t.genEta->at(imax_right2)) {
                imax_right2 = i;
            }

            // left: keep top two smallest eta
            if (imax_left < 0 || pfeta < t.genEta->at(imax_left)) {
                imax_left2 = imax_left;
                imax_left  = i;
            } else if (imax_left2 < 0 || pfeta < t.genEta->at(imax_left2)) {
                imax_left2 = i;
            }
        }

        // Find Emax in each region
        for (int ibin_eta=1; ibin_eta<=h_pf_E_ient->GetNbinsX(); ibin_eta++) {
            double eta = h_pf_E_ient->GetXaxis()->GetBinCenter(ibin_eta);
            double E_a = -1., E_n = -1., E_c = -1.;
            for (int ibin_E=1; ibin_E<=h_pf_E_ient->GetNbinsY(); ibin_E++) {
                if (h_pf_E_ient->GetBinContent(ibin_eta, ibin_E) > 0) 
                    E_a = h_pf_E_ient->GetYaxis()->GetBinCenter(ibin_E);

                if (h_npf_E_ient->GetBinContent(ibin_eta, ibin_E) > 0) 
                    E_n = h_npf_E_ient->GetYaxis()->GetBinCenter(ibin_E);

                if (h_cpf_E_ient->GetBinContent(ibin_eta, ibin_E) > 0) 
                    E_c = h_cpf_E_ient->GetYaxis()->GetBinCenter(ibin_E);
            }
            h_pf_Emax->Fill(eta, E_a, weight);
            h_npf_Emax->Fill(eta, E_n, weight);
            h_cpf_Emax->Fill(eta, E_c, weight);
        }
        delete h_pf_E_ient;
        delete h_npf_E_ient;
        delete h_cpf_E_ient;

        // dijet rapidity
        if (t.nref>0) {
            jet1.SetPtEtaPhiM(t.jtpt[0], t.jteta[0], t.jtphi[0], t.jtm[0]);
            jet2.SetPtEtaPhiM(t.jtpt[1], t.jteta[1], t.jtphi[1], t.jtm[1]);
            dijetY = (jet1+jet2).Rapidity();
        } else {
            dijetY = -999.;
        }
    

        // rapidity gaps (full range if nothing passes the threshold)
        double deta_right = etaEdge;
        if (imax_right >= 0) deta_right = etaEdge - t.genEta->at(imax_right);
        double deta_left = etaEdge;
        if (imax_left >= 0) deta_left = etaEdge + t.genEta->at(imax_left);

        h_y_vs_rapgap_rl->Fill(dijetY, deta_right, deta_left, weight);

        double deta_smaller = std::min(deta_right, deta_left);
        double deta_larger  = std::max(deta_right, deta_left);
        h_y_vs_rapgap_sl->Fill(dijetY, deta_smaller, deta_larger, weight);

        // gaps from the second rightmost / leftmost candidates
        double deta_right2 = etaEdge;
        if (imax_right2 >= 0) deta_right2 = etaEdge - t.genEta->at(imax_right2);
        double deta_left2 = etaEdge;
        if (imax_left2 >= 0) deta_left2 = etaEdge + t.genEta->at(imax_left2);

        h_y_vs_rapgap2_rl->Fill(dijetY, deta_right2, deta_left2, weight);

        double deta_smaller2 = std::min(deta_right2, deta_left2);
        double deta_larger2  = std::max(deta_right2, deta_left2);
        h_y_vs_rapgap2_sl->Fill(dijetY, deta_smaller2, deta_larger2, weight);
    }

    t.EntryCount();

    TFile *f = new TFile(fout, "recreate");

    h_pf_E->Write();
    h_pf_pt->Write();
    h_pf_E_Ethr->Write();
    h_pf_pt_Ethr->Write();

    h_npf_E->Write();
    h_npf_pt->Write();
    h_npf_E_Ethr->Write();
    h_npf_pt_Ethr->Write();

    h_cpf_E->Write();
    h_cpf_pt->Write();
    h_cpf_E_Ethr->Write();
    h_cpf_pt_Ethr->Write();
    h_cpf_E_pTthr->Write();
    h_cpf_pt_pTthr->Write();

    h_pf_Emax->Write();
    h_npf_Emax->Write();
    h_cpf_Emax->Write();

    h_y_vs_rapgap_rl->Write();
    h_y_vs_rapgap_sl->Write();
    h_y_vs_rapgap2_rl->Write();
    h_y_vs_rapgap2_sl->Write();
    f->Close();
}

