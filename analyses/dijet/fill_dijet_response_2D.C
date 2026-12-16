#include "../common/tree.h"

void fill_dijet_response_2D(TString fin="", TString fout="dijet_response_2D.root")
{
    std::cout << "Input file: " << fin << std::endl;
    std::cout << "Output file: " << fout << std::endl;

    tree t("ak4PFJetAnalyzer/t");
    if (fin != "") {
        t.Add(fin);
    } else {
        t.Add("/u/user/lidakal/SE_UserHome/GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2/crab_GNucleus-Diffraction-PhotonBeamA_Pthat10_5p36TeV_v2-forest_lx/261202_080704/0000/merged_HiForestMiniAOD.root");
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

    // binning for the 1D (single-jet) responses -- adjust to your analysis binning
    const Int_t njetpt_bins = 10;
    const Float_t jetpt_bins[] = {
        0, 10, 15, 20, 25, 30, 40, 50, 70, 100, 200 // last bin overflow
    };

    const Int_t njeteta_bins = 12;
    const Float_t jeteta_bins[] = {
        -3.0, -2.5, -2.0, -1.5, -1.0, -0.5,
         0.0,
         0.5,  1.0,  1.5,  2.0,  2.5,  3.0
    };

    // cuts for the 1D jet responses
    const double jet_eta_max = 1.0;   // jet pT response: |eta| < 1
    const double jet_pt_min  = 15.0;  // jet eta response: pT > 15

    // LOOSE dijet selection used for the 1D responses (looser than passFilter's
    // analysis selection, so migrations across the analysis boundaries are visible)
    const double jet_pt_loose  = 15.0; // both leading jets: pT > 15
    const double jet_eta_loose = 2.5;  // both leading jets: |eta| < 2.5

    // yjj binning for the 1D response: same edges as above, extended to |yjj| < 2.5
    // since the loose selection is no longer restricted to |yjj| < 1
    const Int_t nyjj1d_bins = 20;
    const Float_t yjj1d_bins[] = {
        -2.50, -2.25, -2.00, -1.75, -1.50, -1.25, -1.00, -0.75, -0.50, -0.25,
         0.00,
         0.25,  0.50,  0.75,  1.00,  1.25,  1.50,  1.75,  2.00,  2.25,  2.50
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

    // ---- 1D responses ----
    // indices: [i1d][isample]
    //   i1d     : 0 = jet pT (|eta| < 1), 1 = jet eta (pT > 15), 2 = yjj
    //   isample : 0 = full, 1 = half0, 2 = half1
    const int n1d = 3;
    const int I_JTPT = 0, I_JTETA = 1, I_YJJ = 2;
    const TString name1d[n1d] = {"jtpt", "jteta", "yjj"};
    const TString title1d[n1d] = {
        Form("|#eta_{jet}| < %.1f;jet p_{T};", jet_eta_max),
        Form("jet p_{T} > %.0f;jet #eta;", jet_pt_min),
        "loose dijet selection;y_{jj};"
    };
    const Int_t nbins1d[n1d] = {njetpt_bins, njeteta_bins, nyjj1d_bins};
    const Float_t *bins1d[n1d] = {jetpt_bins, jeteta_bins, yjj1d_bins};

    TH1F *h1_reco_all[n1d][nsample];
    TH1F *h1_reco_passGen[n1d][nsample];
    TH1F *h1_gen_all[n1d][nsample];
    TH1F *h1_gen_passReco[n1d][nsample];
    RooUnfoldResponse *resp1d[n1d][nsample];

    for (int i1 = 0; i1 < n1d; i1++) {
        for (int is = 0; is < nsample; is++) {
            TString obs = name1d[i1];
            TString suffix = sample_names[is];
            TString title = title1d[i1];

            auto book1 = [&](TString name) {
                return new TH1F(name, title, nbins1d[i1], bins1d[i1]);
            };

            h1_reco_all[i1][is]     = book1("h_reco_" + obs + "_all" + suffix);
            h1_reco_passGen[i1][is] = book1("h_reco_" + obs + "_passGen" + suffix);
            h1_gen_all[i1][is]      = book1("h_gen_" + obs + "_all" + suffix);
            h1_gen_passReco[i1][is] = book1("h_gen_" + obs + "_passReco" + suffix);

            resp1d[i1][is] = new RooUnfoldResponse(
                h1_reco_all[i1][is], h1_gen_all[i1][is],
                "resp_" + obs + suffix, title);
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

        // ============================================================
        // LOOSE selection -> 1D individual responses
        //   reco: passFilter(true,true,false,false,false) + both jets pT > 15, |eta| < 2.5
        //   gen : passFilterGen with all flags off       + both jets pT > 15, |eta| < 2.5
        // The analysis selections (passFilter / qt<pt / yjj range) are applied afterwards
        // for the 2D responses only.
        // ============================================================
        bool passRecoLoose = t.passFilter(ient, true, true, false, false, false);
        if (passRecoLoose) {
            for (int j = 0; j < 2; j++) {
                if (!(t.jtpt[j] > jet_pt_loose && std::abs(t.jteta[j]) < jet_eta_loose)) {
                    passRecoLoose = false;
                    break;
                }
            }
        }

        bool passGenLoose = t.passFilterGen(ient, false, false, false, false, false);
        if (passGenLoose) {
            for (int j = 0; j < 2; j++) {
                if (!(t.genpt[j] > jet_pt_loose && std::abs(t.geneta[j]) < jet_eta_loose)) {
                    passGenLoose = false;
                    break;
                }
            }
        }

        double yjj_reco_loose = -999., yjj_gen_loose = -999.;
        if (passRecoLoose) {
            TLorentzVector j1, j2;
            j1.SetPtEtaPhiM(t.jtpt[0], eta_sign*t.jteta[0], t.jtphi[0], t.jtm[0]);
            j2.SetPtEtaPhiM(t.jtpt[1], eta_sign*t.jteta[1], t.jtphi[1], t.jtm[1]);
            yjj_reco_loose = (j1 + j2).Rapidity();
        }
        if (passGenLoose) {
            TLorentzVector j1, j2;
            j1.SetPtEtaPhiM(t.genpt[0], eta_sign*t.geneta[0], t.genphi[0], t.genm[0]);
            j2.SetPtEtaPhiM(t.genpt[1], eta_sign*t.geneta[1], t.genphi[1], t.genm[1]);
            yjj_gen_loose = (j1 + j2).Rapidity();
        }

        for (int is : {0, ihalf}) {
            // reco distributions
            if (passRecoLoose) {
                h1_reco_all[I_YJJ][is]->Fill(yjj_reco_loose, weight);
                for (int j = 0; j < 2; j++) {
                    const double jpt  = t.jtpt[j];
                    const double jeta = eta_sign * t.jteta[j];
                    if (std::abs(jeta) < jet_eta_max) h1_reco_all[I_JTPT][is]->Fill(jpt, weight);
                    if (jpt > jet_pt_min)             h1_reco_all[I_JTETA][is]->Fill(jeta, weight);
                }
            }

            // gen distributions
            if (passGenLoose) {
                h1_gen_all[I_YJJ][is]->Fill(yjj_gen_loose, weight);
                for (int j = 0; j < 2; j++) {
                    const double jpt  = t.genpt[j];
                    const double jeta = eta_sign * t.geneta[j];
                    if (std::abs(jeta) < jet_eta_max) h1_gen_all[I_JTPT][is]->Fill(jpt, weight);
                    if (jpt > jet_pt_min)             h1_gen_all[I_JTETA][is]->Fill(jeta, weight);
                }
            }

            // responses: reco jet j is matched to gen jet j (same index);
            // the cut must be satisfied by both the reco and the gen jet
            if (passRecoLoose && passGenLoose) {
                h1_reco_passGen[I_YJJ][is]->Fill(yjj_reco_loose, weight);
                h1_gen_passReco[I_YJJ][is]->Fill(yjj_gen_loose, weight);
                resp1d[I_YJJ][is]->Fill(yjj_reco_loose, yjj_gen_loose, weight);

                for (int j = 0; j < 2; j++) {
                    const double jpt_reco  = t.jtpt[j];
                    const double jpt_gen   = t.genpt[j];
                    const double jeta_reco = eta_sign * t.jteta[j];
                    const double jeta_gen  = eta_sign * t.geneta[j];

                    if (std::abs(jeta_reco) < jet_eta_max && std::abs(jeta_gen) < jet_eta_max) {
                        h1_reco_passGen[I_JTPT][is]->Fill(jpt_reco, weight);
                        h1_gen_passReco[I_JTPT][is]->Fill(jpt_gen, weight);
                        resp1d[I_JTPT][is]->Fill(jpt_reco, jpt_gen, weight);
                    }

                    if (jpt_reco > jet_pt_min && jpt_gen > jet_pt_min) {
                        h1_reco_passGen[I_JTETA][is]->Fill(jeta_reco, weight);
                        h1_gen_passReco[I_JTETA][is]->Fill(jeta_gen, weight);
                        resp1d[I_JTETA][is]->Fill(jeta_reco, jeta_gen, weight);
                    }
                }
            }
        }

        // ============================================================
        // ANALYSIS selection -> 2D responses
        // ============================================================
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

        // Fill responses
        if (passReco && passGen) {
            n_matched++;

            // 2D responses: reco and gen must be in the same yjj bin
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
    for (int i1 = 0; i1 < n1d; i1++) {
        for (int is = 0; is < nsample; is++) {
            h1_reco_all[i1][is]->Write();
            h1_reco_passGen[i1][is]->Write();
            h1_gen_all[i1][is]->Write();
            h1_gen_passReco[i1][is]->Write();
            resp1d[i1][is]->Write();

            // Also save the response matrix as a plain 2D histogram (x = reco, y = gen)
            // so it can be browsed/drawn directly without RooUnfold
            TH2D *h_resp2D = (TH2D*) resp1d[i1][is]->Hresponse()->Clone("h_resp2D_" + name1d[i1] + sample_names[is]);
            h_resp2D->SetDirectory(0);
            TObjArray *tok = title1d[i1].Tokenize(";"); // [0] = selection, [1] = observable label
            h_resp2D->SetTitle(Form("%s;reco %s;gen %s",
                                    tok->At(0)->GetName(), tok->At(1)->GetName(), tok->At(1)->GetName()));
            delete tok;
            h_resp2D->Write();
            delete h_resp2D;
        }
    }
    f->Close();
}