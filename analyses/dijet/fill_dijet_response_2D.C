#include "../common/tree.h"

void fill_dijet_response_2D(TString fin="", TString fout="dijet_response_2D.root")
{
    std::cout << "Input file: " << fin << std::endl;
    std::cout << "Output file: " << fout << std::endl;

    tree t("ak4PFJetAnalyzer/t");
    if (fin != "") {
        t.Add(fin);
    } else {
        t.Add("/u/user/lidakal/SE_UserHome/GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2/crab_GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2-forest_v2/260908_062207/0000/HiForestMiniAOD_*.root");
    }
    t.Init();

    // templates: only the binning is used 
    const Int_t nqt_bins = 8;
    const Float_t qt_bins[] = {
        0, 5, 10, 15, 20, 25, 30, 40, 100. // last bin overflow
    };

    const Int_t ncos_bins = 20;
    const Float_t cos_bins[] = {
        -1.0, -0.9, -0.8, -0.7, -0.6, 
        -0.5, -0.4, -0.3, -0.2, -0.1, 
        0.0, 
        0.1, 0.2, 0.3, 0.4, 0.5,
        0.6, 0.7, 0.8, 0.9, 1.0
    };

    const Int_t nyjj_bins = 8;
    const Float_t yjj_bins[] = {
        -1.00, -0.75, -0.50, -0.25, 
        0.00, 
        0.25, 0.50, 0.75, 1.00
    };

    // returns the yjj bin index [0, nyjj_bins), or -1 if outside the range
    auto findYjjBin = [&](double y) -> int {
        for (int i = 0; i < nyjj_bins; i++) {
            if (y >= yjj_bins[i] && y < yjj_bins[i+1]) return i;
        }
        return -1;
    };

    // indices: [iobs][isample][iy]
    //   iobs    : 0 = cos2PHI, 1 = cos4PHI
    //   isample : 0 = full,    1 = half0,  2 = half1
    //   iy      : yjj bin
    const int nobs = 2;
    const int nsample = 3;
    const TString obs_names[nobs] = {"cos2PHI", "cos4PHI"};
    const TString sample_names[nsample] = {"", "_half0", "_half1"};

    // observable distributions and responses
    TH2F *h_reco_all[nobs][nsample][nyjj_bins];
    TH2F *h_reco_passGen[nobs][nsample][nyjj_bins];
    TH2F *h_gen_all[nobs][nsample][nyjj_bins];
    TH2F *h_gen_passReco[nobs][nsample][nyjj_bins];
    RooUnfoldResponse *resp[nobs][nsample][nyjj_bins];

    for (int iobs = 0; iobs < nobs; iobs++) {
        for (int is = 0; is < nsample; is++) {
            for (int iy = 0; iy < nyjj_bins; iy++) {
                TString obs = obs_names[iobs];
                TString suffix = sample_names[is] + Form("_yjj%d", iy);
                TString title = Form("%.2f < yjj < %.2f;qt;%s", yjj_bins[iy], yjj_bins[iy+1], obs.Data());

                auto book = [&](TString name) {
                    return new TH2F(name, title, nqt_bins, qt_bins, ncos_bins, cos_bins);
                };

                h_reco_all[iobs][is][iy]     = book("h_reco_" + obs + "_all" + suffix);
                h_reco_passGen[iobs][is][iy] = book("h_reco_" + obs + "_passGen" + suffix);
                h_gen_all[iobs][is][iy]      = book("h_gen_" + obs + "_all" + suffix);
                h_gen_passReco[iobs][is][iy] = book("h_gen_" + obs + "_passReco" + suffix);

                resp[iobs][is][iy] = new RooUnfoldResponse(
                    h_reco_all[iobs][is][iy], h_gen_all[iobs][is][iy],
                    "resp_" + obs + suffix, title);
            }
        }
    }

    // Random number generator
    std::random_device rd;  
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0., 1.);

    // bookkeeping: events passing reco and gen, and those landing in different yjj bins
    Long64_t n_matched = 0, n_yjj_migrated = 0;

    for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if (ient % 10000 == 0)
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        t.GetEntry(ient);
        double weight = t.weight;

        // Randomize jet1 and jet2 to avoid bias in QT and PT calculation
        bool swap_jets = (dis(gen) < 0.5);

        // Randomize split responses
        bool half0 = (dis(gen) < 0.5);
        const int ihalf = half0 ? 1 : 2;

        // RECO selections
        bool passReco = t.passFilter(ient, true, true, true, true, true);
        double frg = t.FRG, brg = t.BRG;
        double eta_sign = 1.;
        if (t.FRG > t.BRG) {
            eta_sign = -1.;
            std::swap(frg, brg); // make it so frg=smaller gap
        } 

        double qt_reco=0., pt_reco=0., yjj_reco=-999.;
        double cos_reco[nobs] = {-999., -999.};
        int iy_reco = -1;
        if (passReco) { 
            TLorentzVector jet1, jet2;
            jet1.SetPtEtaPhiM(t.jtpt[0], eta_sign*t.jteta[0], t.jtphi[0], t.jtm[0]);
            jet2.SetPtEtaPhiM(t.jtpt[1], eta_sign*t.jteta[1], t.jtphi[1], t.jtm[1]);
            if (swap_jets) std::swap(jet1, jet2);

            // Calculate observables
            TLorentzVector QT = jet1 + jet2;
            TLorentzVector PT = 0.5 * (jet1 - jet2); // Only for transverse use, do not use as a 4-vector
        
            qt_reco   = QT.Pt();
            pt_reco   = PT.Pt();
            yjj_reco  = QT.Rapidity();

            double dot2D = QT.Px()*PT.Px() + QT.Py()*PT.Py();
            double cosPHI = dot2D / (QT.Pt() * PT.Pt());
            cos_reco[0] = 2.0 * cosPHI * cosPHI - 1.0;
            cos_reco[1] = 2.0 * cos_reco[0] * cos_reco[0] - 1.0;

            iy_reco = findYjjBin(yjj_reco);
            passReco = (qt_reco < pt_reco) && (iy_reco >= 0);

            if (passReco) {
                for (int iobs = 0; iobs < nobs; iobs++) {
                    for (int is : {0, ihalf}) {
                        h_reco_all[iobs][is][iy_reco]->Fill(qt_reco, cos_reco[iobs], weight);
                    }
                }
            }
        }

        // GEN selections
        bool passGen  = t.passFilterGen(ient, false, false, true, true, false); 

        double qt_gen=0., pt_gen=0., yjj_gen=-999.;
        double cos_gen[nobs] = {-999., -999.};
        int iy_gen = -1;
        if (passGen) { 
            TLorentzVector jet1, jet2;
            jet1.SetPtEtaPhiM(t.genpt[0], eta_sign*t.geneta[0], t.genphi[0], t.genm[0]);
            jet2.SetPtEtaPhiM(t.genpt[1], eta_sign*t.geneta[1], t.genphi[1], t.genm[1]);
            if (swap_jets) std::swap(jet1, jet2);

            // Calculate observables
            TLorentzVector QT = jet1 + jet2;
            TLorentzVector PT = 0.5 * (jet1 - jet2); // Only for transverse use, do not use as a 4-vector
        
            qt_gen   = QT.Pt();
            pt_gen   = PT.Pt();
            yjj_gen  = QT.Rapidity();

            double dot2D = QT.Px()*PT.Px() + QT.Py()*PT.Py();
            double cosPHI = dot2D / (QT.Pt() * PT.Pt());
            cos_gen[0] = 2.0 * cosPHI * cosPHI - 1.0;
            cos_gen[1] = 2.0 * cos_gen[0] * cos_gen[0] - 1.0;

            iy_gen = findYjjBin(yjj_gen);
            passGen = (qt_gen < pt_gen) && (iy_gen >= 0);

            if (passGen) {
                for (int iobs = 0; iobs < nobs; iobs++) {
                    for (int is : {0, ihalf}) {
                        h_gen_all[iobs][is][iy_gen]->Fill(qt_gen, cos_gen[iobs], weight);
                    }
                }
            }
        }

        if (passReco && !passGen) {
            std::cout << "ient=" << ient << std::endl;
            std::cout << std::endl;
            std::cout << "pt1_reco=" << t.jtpt[0] << ", pt1_gen=" << t.genpt[0] << std::endl;
            std::cout << "pt2_reco=" << t.jtpt[1] << ", pt2_gen=" << t.genpt[1] << std::endl;
            std::cout << "pt3_reco=" << t.jtpt[2] << ", pt3_gen=" << t.genpt[2] << std::endl;
            std::cout << std::endl;

            std::cout << "eta1_reco=" << t.jteta[0] << ", eta1_gen=" << t.geneta[0] << std::endl;
            std::cout << "eta2_reco=" << t.jteta[1] << ", eta2_gen=" << t.geneta[1] << std::endl;
            std::cout << "eta3_reco=" << t.jteta[2] << ", eta3_gen=" << t.geneta[2] << std::endl;
            std::cout << std::endl;

            std::cout << "phi1_reco=" << t.jtphi[0] << ", phi1_gen=" << t.genphi[0] << std::endl;
            std::cout << "phi2_reco=" << t.jtphi[1] << ", phi2_gen=" << t.genphi[1] << std::endl;
            std::cout << "phi3_reco=" << t.jtphi[2] << ", phi3_gen=" << t.genphi[2] << std::endl;
            std::cout << std::endl;

            std::cout << "yjj_reco=" << yjj_reco << ", yjj_gen=" << yjj_gen << std::endl;
            std::cout << std::endl;

            

        }

        // Fill responses: reco and gen must be in the same yjj bin
        if (passReco && passGen) {
            n_matched++;
            if (iy_reco != iy_gen) {
                n_yjj_migrated++;
                continue;
            }
            const int iy = iy_reco;

            for (int iobs = 0; iobs < nobs; iobs++) {
                for (int is : {0, ihalf}) {
                    h_reco_passGen[iobs][is][iy]->Fill(qt_reco, cos_reco[iobs], weight);
                    h_gen_passReco[iobs][is][iy]->Fill(qt_gen, cos_gen[iobs], weight);
                    resp[iobs][is][iy]->Fill(qt_reco, cos_reco[iobs], qt_gen, cos_gen[iobs], weight);
                }
            }
        }
    }
    t.EntryCount();

    std::cout << "Events passing reco and gen: " << n_matched
              << ", of which in different yjj bins: " << n_yjj_migrated << std::endl;

    TFile *f = new TFile(fout, "recreate");
    for (int iobs = 0; iobs < nobs; iobs++) {
        for (int is = 0; is < nsample; is++) {
            for (int iy = 0; iy < nyjj_bins; iy++) {
                h_reco_all[iobs][is][iy]->Write();
                h_reco_passGen[iobs][is][iy]->Write();
                h_gen_all[iobs][is][iy]->Write();
                h_gen_passReco[iobs][is][iy]->Write();
                resp[iobs][is][iy]->Write();
            }
        }
    }
    f->Close();
}