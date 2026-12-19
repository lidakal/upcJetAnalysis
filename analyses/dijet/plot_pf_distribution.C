#include "../common/tree.h"
#include "../common/bins.h"

void plot_pf_distribution(TString fin="", TString fout="pf_distribution.root") 
{
    // -----------------------------------------------------------------
    //               Load input
    // -----------------------------------------------------------------
    
    std::cout << "Input file: " << fin << std::endl;
    std::cout << "Output file: " << fout << std::endl;

    tree t("ak0PFJetAnalyzer/t");
    if (fin != "") {
        t.Add(fin);
    } else {
        // t.Add("/u/user/lidakal/SE_UserHome/HIForward0/crab_HIForward0_HIRun2023A-16Jan2024-v1_ZDCjson-forest_byLS/261204_085137/0000/HiForestMiniAOD_100.root");
        // t.Add("/u/user/lidakal/SE_UserHome/GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2/crab_GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2-forest_v2/260908_062207/0000/HiForestMiniAOD_*.root");
        // t.Add("/u/user/lidakal/SE_UserHome/GNucleus-Diffraction-PhotonBeamB_Pthat10_5p36TeV/crab_GNucleus-Diffraction-PhotonBeamB_Pthat10_5p36TeV-forest_v2/260813_082421/0000/HiForestMiniAOD_1*.root");
        // t.Add("/u/user/lidakal/SE_UserHome/HIForward0/crab_HiForward0_HIRun2025A-PromptReco-v1_ZDCjson/261026_055856/0006/HiForestMiniAOD_*.root");
        // t.Add("root://cluster142.knu.ac.kr//store/user/lkalipol//gmgm2qqbar_pthat10_5p36TeV_v2/crab_gmgm2qqbar_pthat10_5p36TeV-FOREST/261114_063954/0000/HiForestMiniAOD_1*.root");
        t.Add("/u/user/lidakal/SE_UserHome/HIEmptyBX/crab_HiEmptyBX_HIRun2023A-16Jan2024-v1_ZDCjson_v2/260710_034030/0000/HiForestMiniAOD_100.root");
    }
    t.Init();

    // -----------------------------------------------------------------
    //               Helper functions
    // -----------------------------------------------------------------

    auto bookE = [&](TString name) {
                        return new TH3F(name, "x=eta, y=phi, z=E", neta_bins_pf, eta_bins_pf, nphi_bins, phi_bins, nE_bins, E_bins);
                    };
    auto bookET = [&](TString name) {
                        return new TH3F(name, "x=eta, y=phi, z=ET", neta_bins_pf, eta_bins_pf, nphi_bins, phi_bins, nE_bins, E_bins);
                    };
    auto bookPT = [&](TString name) {
                        return new TH3F(name, "x=eta, y=phi, z=pT", neta_bins_pf, eta_bins_pf, nphi_bins, phi_bins, npt_bins, pt_bins);
                    };

    // -----------------------------------------------------------------
    //                 Book histograms
    // -----------------------------------------------------------------

    std::vector<TString> species = {"X", "h", "e", "mu", "gamma", "h0", "h_HF", "egamma_HF"};
    std::vector<TH3F*>   histos_E, histos_ET, histos_PT;
    for (int i = 0; i < species.size(); i++) {
        histos_E.push_back(bookE("h_" + species[i] + "_E"));
        histos_ET.push_back(bookET("h_" + species[i] + "_ET"));
        histos_PT.push_back(bookPT("h_" + species[i] + "_PT"));
    }

    // -----------------------------------------------------------------
    //                 Loop over entries
    // -----------------------------------------------------------------

    for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if (ient % 100000 == 0)
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        // if (ient < 100000) continue;
        // if (ient > 1000) break;

        t.GetEntry(ient); 

        if (t.fileNames[0].Contains("HIEmptyBX")) {
            if (!(t.HLT_HIL1NotBptxOR==1)) continue; 
        } else {
            // hlt, zdc, dijet, add. activity, rapidity gap selections
            if (!t.passFilter(ient, true, true, true, true, false)) continue; 
        }      
        double w = t.weight;

        // -----------------------------------------------------------------
        //                 Loop over PF cands
        // -----------------------------------------------------------------

        for (int i=0; i<t.nPF; i++) {
            double pfeta = t.pfEta->at(i);
            double pfphi = t.pfPhi->at(i);
            double pfe   = t.pfE  ->at(i);
            double pfpt  = t.pfPt ->at(i);
            int    pfid  = t.pfId ->at(i);

            double pfet = pfe / std::cosh(pfeta);

            histos_E[pfid]->Fill(pfeta, pfphi, pfe, w);
            histos_ET[pfid]->Fill(pfeta, pfphi, pfet, w);
            histos_PT[pfid]->Fill(pfeta, pfphi, pfpt, w);
        }
    }

    // -----------------------------------------------------------------
    //                 Write output
    // -----------------------------------------------------------------

    TFile *f = new TFile(fout, "recreate");
    for (int i = 0; i < species.size(); i++) {
        histos_E[i]->Write();
        histos_ET[i]->Write();
        histos_PT[i]->Write();
    }
    f->Close();
}