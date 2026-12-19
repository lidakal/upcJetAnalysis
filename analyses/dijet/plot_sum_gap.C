#include "../common/tree.h"
#include "../common/bins.h"

// id = CMS pf id, p = et / pt, eta = pf eta used for neutral hadrons
bool passThreshold(int id, double pt, double e, double eta) {
    double et = e / std::cosh(eta);

    switch (id) {
    case 1: // h
        return (pt > 0.4);
    case 2: // e
        return (pt > 2.0);
    case 3:  // mu
        return (pt > 1.0);
    case 4: // gamma
        return (et > 1.0);
    case 5: // h0
        if (std::abs(eta) < 1.4) return (et > 3.0);
        else return (et > 1.0);
    case 6: // h_HF
        return (e > 3.0);
    case 7: // egamma_HF
        return (e > 3.0);
    }

    return false;
}

template <typename T>
std::vector<size_t> sort_indices(const std::vector<T> &v) {

  // initialize original index locations
  std::vector<size_t> idx(v.size());
  iota(idx.begin(), idx.end(), 0);

  // sort indexes based on comparing values in v
  // using std::stable_sort instead of std::sort
  // to avoid unnecessary index re-orderings
  // when v contains elements of equal values 
  stable_sort(idx.begin(), idx.end(),
       [&v](size_t i1, size_t i2) {return v[i1] < v[i2];});

  return idx;
}

void plot_sum_gap(TString fin="", TString fout="sum_gap.root") 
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
        // t.Add("/u/user/lidakal/SE_UserHome/HIForward0/crab_HIForward0_HIRun2023A-16Jan2024-v1_ZDCjson-forest_byLS/261204_085137/0000/HiForestMiniAOD_1*.root");
        t.Add("/u/user/lidakal/SE_UserHome/GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2/crab_GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2-forest_lx/261202_080704/0000/merged_HiForestMiniAOD.root");
        // t.Add("root://cluster142.knu.ac.kr//store/user/lkalipol//gmgm2qqbar_pthat10_5p36TeV_v2/crab_gmgm2qqbar_pthat10_5p36TeV-FOREST/261114_063954/0000/HiForestMiniAOD_1*.root");
        // t.Add("/u/user/lidakal/SE_UserHome/HIEmptyBX/crab_HiEmptyBX_HIRun2023A-16Jan2024-v1_ZDCjson_v2/260710_034030/0000/HiForestMiniAOD_100.root");
    }
    t.Init();

    // -----------------------------------------------------------------
    //               Helper functions
    // -----------------------------------------------------------------

    auto book1D = [&](TString name) {
                        return new TH1F(name, "x=deta", ndeta_bins, deta_bins);
                    };

    auto book2D = [&](TString name) {
                        return new TH2F(name, "x=deta, y=deta", ndeta_bins, deta_bins, ndeta_bins, deta_bins);
                    };

    // -----------------------------------------------------------------
    //                 Book histograms
    // -----------------------------------------------------------------


    auto h_pf_deta_p = book1D("h_pf_deta_p"); // deta between each adjacent pair (plus side)
    auto h_pf_deta_m = book1D("h_pf_deta_m"); // deta between each adjacent pair (minus side)
    auto h_sumgap_pm = book2D("h_sumgap_pm");   // sum of adjacent pair deta; x=plus, y=minus
    auto h_sumgap_sl = book2D("h_sumgap_sl");   // sum of adjacent pair deta; x=smaller, y=larger

    // -----------------------------------------------------------------
    //                 Loop over entries
    // -----------------------------------------------------------------

    for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if (ient % 100000 == 0)
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        // if (ient < 100000) continue;
        // if (ient > 10000) break;

        t.GetEntry(ient); 

        if (t.fileNames[0].Contains("HIEmptyBX")) {
            if (!(t.HLT_HIL1NotBptxOR==1)) continue; 
        } else {
            // hlt, zdc, dijet, add. activity, rapidity gap selections
            if (!t.passFilter(ient, true, true, true, true, false)) continue; 
        }      
        double w = t.weight;

        auto sorted_pf_idx = sort_indices(*t.pfEta); // sorted from -5. to +5

        double mindeta  = 0.5;
        double det_edge = 5.2;
        double last_eta = -det_edge;

        double sum_gap_p = 0.;
        double sum_gap_m = 0.;

        // -----------------------------------------------------------------
        //                 Loop over sorted indices
        // -----------------------------------------------------------------

        for (int i = 0; i < sorted_pf_idx.size(); i++) {
            int idx = sorted_pf_idx[i];
            double pfeta = t.pfEta->at(idx);
            double pfe   = t.pfE  ->at(idx);
            double pfpt  = t.pfPt ->at(idx);
            int    pfid  = t.pfId ->at(idx);

            if (!passThreshold(pfid, pfpt, pfe, pfeta)) continue;

            double deta = 0;

            // check if boundary is crossed
            if ((pfeta * last_eta) < 0) {
                deta = - last_eta;
                h_pf_deta_m->Fill(deta, w);
                if (deta > mindeta) sum_gap_m += deta;
                last_eta = 0.;
            }

            deta = pfeta - last_eta;

            if (pfeta < 0) {
                h_pf_deta_m->Fill(deta, w);
                if (deta > mindeta) sum_gap_m += deta;
            } else {
                h_pf_deta_p->Fill(deta, w);
                if (deta > mindeta) sum_gap_p += deta;
            }
            last_eta = pfeta;
        }

        // -----------------------------------------------------------------
        //                 Add last gap
        // -----------------------------------------------------------------

        double deta = 0.;

        if (last_eta < 0) {
            deta = - last_eta;
            h_pf_deta_m->Fill(deta, w);
            if (deta > mindeta) sum_gap_m += deta;
            last_eta = 0;
        }
        
        deta = det_edge - last_eta;
        h_pf_deta_p->Fill(deta, w);
        if (deta > mindeta) sum_gap_p += deta;

        // -----------------------------------------------------------------
        //                 Fill historams
        // -----------------------------------------------------------------

        double smaller_sum_gap = sum_gap_p,
               larger_sum_gap  = sum_gap_m;
        if (smaller_sum_gap > larger_sum_gap) std::swap(smaller_sum_gap, larger_sum_gap);

        h_sumgap_pm->Fill(sum_gap_p, sum_gap_m, w);
        h_sumgap_sl->Fill(smaller_sum_gap, larger_sum_gap, w);
    }

    t.EntryCount();

    // -----------------------------------------------------------------
    //                 Write output
    // -----------------------------------------------------------------

    TFile *f = new TFile(fout, "recreate");
    for (auto h : {h_pf_deta_p, h_pf_deta_m}) {
        h->Write();
    }
    for (auto h : {h_sumgap_pm, h_sumgap_sl}) {
        h->Write();
    }
    f->Close();
}