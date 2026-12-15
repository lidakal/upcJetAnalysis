
#include "../common/tree.h"

void fill_dijet_response_3D(TString fin="", TString fout="dijet_response_3D.root")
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

    // observable distributions
    TH3F *h_reco_cos2PHI_all  = new TH3F("h_reco_cos2PHI_all", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos2PHI_passGen  = new TH3F("h_reco_cos2PHI_passGen", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos2PHI_all_half0  = new TH3F("h_reco_cos2PHI_all_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos2PHI_passGen_half0  = new TH3F("h_reco_cos2PHI_passGen_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos2PHI_all_half1  = new TH3F("h_reco_cos2PHI_all_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos2PHI_passGen_half1  = new TH3F("h_reco_cos2PHI_passGen_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);

    TH3F *h_reco_cos4PHI_all  = new TH3F("h_reco_cos4PHI_all", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos4PHI_passGen  = new TH3F("h_reco_cos4PHI_passGen", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos4PHI_all_half0  = new TH3F("h_reco_cos4PHI_all_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos4PHI_passGen_half0  = new TH3F("h_reco_cos4PHI_passGen_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos4PHI_all_half1  = new TH3F("h_reco_cos4PHI_all_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_reco_cos4PHI_passGen_half1  = new TH3F("h_reco_cos4PHI_passGen_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);

    TH3F *h_gen_cos2PHI_all  = new TH3F("h_gen_cos2PHI_all", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos2PHI_passReco  = new TH3F("h_gen_cos2PHI_passReco", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos2PHI_all_half0  = new TH3F("h_gen_cos2PHI_all_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos2PHI_passReco_half0  = new TH3F("h_gen_cos2PHI_passReco_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos2PHI_all_half1  = new TH3F("h_gen_cos2PHI_all_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos2PHI_passReco_half1  = new TH3F("h_gen_cos2PHI_passReco_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);

    TH3F *h_gen_cos4PHI_all  = new TH3F("h_gen_cos4PHI_all", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos4PHI_passReco  = new TH3F("h_gen_cos4PHI_passReco", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos4PHI_all_half0  = new TH3F("h_gen_cos4PHI_all_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos4PHI_passReco_half0  = new TH3F("h_gen_cos4PHI_passReco_half0", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos4PHI_all_half1  = new TH3F("h_gen_cos4PHI_all_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);
    TH3F *h_gen_cos4PHI_passReco_half1  = new TH3F("h_gen_cos4PHI_passReco_half1", "x=qt, y=cos, z=yjj", nqt_bins, qt_bins, ncos_bins, cos_bins, nyjj_bins, yjj_bins);

    // responses
    RooUnfoldResponse resp_cos2PHI(h_reco_cos2PHI_all, h_gen_cos2PHI_all, "resp_cos2PHI", "qt, cos2PHI, yjj");
    RooUnfoldResponse resp_cos2PHI_half0(h_reco_cos2PHI_all, h_gen_cos2PHI_all, "resp_cos2PHI_half0", "qt, cos2PHI, yjj");
    RooUnfoldResponse resp_cos2PHI_half1(h_reco_cos2PHI_all, h_gen_cos2PHI_all, "resp_cos2PHI_half1", "qt, cos2PHI, yjj");

    RooUnfoldResponse resp_cos4PHI(h_reco_cos2PHI_all, h_gen_cos2PHI_all, "resp_cos4PHI", "qt, cos4PHI, yjj");
    RooUnfoldResponse resp_cos4PHI_half0(h_reco_cos2PHI_all, h_gen_cos2PHI_all, "resp_cos4PHI_half0", "qt, cos4PHI, yjj");
    RooUnfoldResponse resp_cos4PHI_half1(h_reco_cos2PHI_all, h_gen_cos2PHI_all, "resp_cos4PHI_half1", "qt, cos4PHI, yjj");

    // Random number generator
    std::random_device rd;  
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0., 1.);

    for (Long64_t ient=0; ient<t.GetEntries(); ient++) {
        if (ient % 10000 == 0)
            std::cout << "Processing entry " << ient << "/" << t.GetEntries() << std::endl;

        t.GetEntry(ient);
        double weight = t.weight;

        // Randomize jet1 and jet2 to avoid bias in QT and PT calculation
        bool swap_jets = (dis(gen) < 0.5);

        // Randomize split responses
        bool half0 = (dis(gen) < 0.5);

        // RECO selections
        bool passReco = t.passFilter(ient, true, true, true, true, true);
        double frg = t.FRG, brg = t.BRG;

        double qt_reco=0., pt_reco=0., minv_reco=0., yjj_reco=0.,
               cos2PHI_reco=-999., cos4PHI_reco=-999.;
        if (passReco) { 
            TLorentzVector jet1, jet2;
            if (t.FRG > t.BRG) {
                jet1.SetPtEtaPhiM(t.jtpt[0], -t.jteta[0], t.jtphi[0], t.jtm[0]);
                jet2.SetPtEtaPhiM(t.jtpt[1], -t.jteta[1], t.jtphi[1], t.jtm[1]);
                std::swap(frg, brg); // make it so frg=smaller gap
            } else {
                jet1.SetPtEtaPhiM(t.jtpt[0], t.jteta[0], t.jtphi[0], t.jtm[0]);
                jet2.SetPtEtaPhiM(t.jtpt[1], t.jteta[1], t.jtphi[1], t.jtm[1]);
            }
            
            if (swap_jets) {
                std::swap(jet1, jet2);
            }

            // Calculate observables
            TLorentzVector QT = jet1 + jet2;
            TLorentzVector PT = 0.5 * (jet1 - jet2); // Only for transverse use, do not use as a 4-vector
        
            qt_reco   = QT.Pt();
            pt_reco   = PT.Pt();
            minv_reco = QT.M();
            yjj_reco  = QT.Rapidity();

            double dot2D = QT.Px()*PT.Px() + QT.Py()*PT.Py();
            double cosPHI = dot2D / (QT.Pt() * PT.Pt());
            cos2PHI_reco = 2.0 * cosPHI * cosPHI - 1.0;
            cos4PHI_reco = 2 * cos2PHI_reco * cos2PHI_reco - 1.0;

            if (qt_reco < pt_reco) {
                h_reco_cos2PHI_all->Fill(qt_reco, cos2PHI_reco, yjj_reco, weight);
                if (half0) h_reco_cos2PHI_all_half0->Fill(qt_reco, cos2PHI_reco, yjj_reco, weight);
                else       h_reco_cos2PHI_all_half1->Fill(qt_reco, cos2PHI_reco, yjj_reco, weight);

                h_reco_cos4PHI_all->Fill(qt_reco, cos4PHI_reco, yjj_reco, weight);
                if (half0) h_reco_cos4PHI_all_half0->Fill(qt_reco, cos4PHI_reco, yjj_reco, weight);
                else       h_reco_cos4PHI_all_half1->Fill(qt_reco, cos4PHI_reco, yjj_reco, weight);
            } else {
                passReco = false;
            }
        }

        // GEN selections
        bool passGen  = t.passFilterGen(ient, false, false, true, true, false); 

        double qt_gen=0., pt_gen=0., minv_gen=0., yjj_gen=0.,
               cos2PHI_gen=-999., cos4PHI_gen=-999.;
        if (passGen) { 
            TLorentzVector jet1, jet2;
            // Do not mirror at gen level 
            jet1.SetPtEtaPhiM(t.genpt[0], t.geneta[0], t.genphi[0], t.genm[0]);
            jet2.SetPtEtaPhiM(t.genpt[1], t.geneta[1], t.genphi[1], t.genm[1]);

            if (swap_jets) std::swap(jet1, jet2);

            // Calculate observables
            TLorentzVector QT = jet1 + jet2;
            TLorentzVector PT = 0.5 * (jet1 - jet2); // Only for transverse use, do not use as a 4-vector
        
            qt_gen   = QT.Pt();
            pt_gen   = PT.Pt();
            minv_gen = QT.M();
            yjj_gen  = QT.Rapidity();

            double dot2D = QT.Px()*PT.Px() + QT.Py()*PT.Py();
            double cosPHI = dot2D / (QT.Pt() * PT.Pt());
            cos2PHI_gen = 2.0 * cosPHI * cosPHI - 1.0;
            cos4PHI_gen = 2 * cos2PHI_gen * cos2PHI_gen - 1.0;

            if (qt_gen < pt_gen) {
                h_gen_cos2PHI_all->Fill(qt_gen, cos2PHI_gen, yjj_gen, weight);
                if (half0) h_gen_cos2PHI_all_half0->Fill(qt_gen, cos2PHI_gen, yjj_gen, weight);
                else       h_gen_cos2PHI_all_half1->Fill(qt_gen, cos2PHI_gen, yjj_gen, weight);

                h_gen_cos4PHI_all->Fill(qt_gen, cos4PHI_gen, yjj_gen, weight);
                if (half0) h_gen_cos4PHI_all_half0->Fill(qt_gen, cos4PHI_gen, yjj_gen, weight);
                else       h_gen_cos4PHI_all_half1->Fill(qt_gen, cos4PHI_gen, yjj_gen, weight);
            } else {
                passGen = false;
            }
        }

        // Fill responses
        if (passReco && passGen) {
            h_reco_cos2PHI_passGen->Fill(qt_reco, cos2PHI_reco, yjj_reco, weight);
            if (half0) h_reco_cos2PHI_passGen_half0->Fill(qt_reco, cos2PHI_reco, yjj_reco, weight);
            else       h_reco_cos2PHI_passGen_half1->Fill(qt_reco, cos2PHI_reco, yjj_reco, weight);

            h_reco_cos4PHI_passGen->Fill(qt_reco, cos4PHI_reco, yjj_reco, weight);
            if (half0) h_reco_cos4PHI_passGen_half0->Fill(qt_reco, cos4PHI_reco, yjj_reco, weight);
            else       h_reco_cos4PHI_passGen_half1->Fill(qt_reco, cos4PHI_reco, yjj_reco, weight);
            
            h_gen_cos2PHI_passReco->Fill(qt_gen, cos2PHI_gen, yjj_gen, weight);
            if (half0) h_gen_cos2PHI_passReco_half0->Fill(qt_gen, cos2PHI_gen, yjj_gen, weight);
            else       h_gen_cos2PHI_passReco_half1->Fill(qt_gen, cos2PHI_gen, yjj_gen, weight);

            h_gen_cos4PHI_passReco->Fill(qt_gen, cos4PHI_gen, yjj_gen, weight);
            if (half0) h_gen_cos4PHI_passReco_half0->Fill(qt_gen, cos4PHI_gen, yjj_gen, weight);
            else       h_gen_cos4PHI_passReco_half1->Fill(qt_gen, cos4PHI_gen, yjj_gen, weight);

            resp_cos2PHI.Fill(qt_reco, cos2PHI_reco, yjj_reco, qt_gen, cos2PHI_gen, yjj_gen, weight);
            if (half0) resp_cos2PHI_half0.Fill(qt_reco, cos2PHI_reco, yjj_reco, qt_gen, cos2PHI_gen, yjj_gen, weight);
            else       resp_cos2PHI_half1.Fill(qt_reco, cos2PHI_reco, yjj_reco, qt_gen, cos2PHI_gen, yjj_gen, weight);

            resp_cos4PHI.Fill(qt_reco, cos4PHI_reco, yjj_reco, qt_gen, cos4PHI_gen, yjj_gen, weight);
            if (half0) resp_cos4PHI_half0.Fill(qt_reco, cos4PHI_reco, yjj_reco, qt_gen, cos4PHI_gen, yjj_gen, weight);
            else       resp_cos4PHI_half1.Fill(qt_reco, cos4PHI_reco, yjj_reco, qt_gen, cos4PHI_gen, yjj_gen, weight);
        }
    }
    t.EntryCount();

    TFile *f = new TFile(fout, "recreate");
    for (auto h : {
        h_reco_cos2PHI_all, h_reco_cos2PHI_passGen, 
        h_reco_cos2PHI_all_half0, h_reco_cos2PHI_passGen_half0,
        h_reco_cos2PHI_all_half1, h_reco_cos2PHI_passGen_half1,

        h_gen_cos2PHI_all, h_gen_cos2PHI_passReco, 
        h_gen_cos2PHI_all_half0, h_gen_cos2PHI_passReco_half0,
        h_gen_cos2PHI_all_half1, h_gen_cos2PHI_passReco_half1,

        h_reco_cos4PHI_all, h_reco_cos4PHI_passGen, 
        h_reco_cos4PHI_all_half0, h_reco_cos4PHI_passGen_half0,
        h_reco_cos4PHI_all_half1, h_reco_cos4PHI_passGen_half1,

        h_gen_cos4PHI_all, h_gen_cos4PHI_passReco, 
        h_gen_cos4PHI_all_half0, h_gen_cos4PHI_passReco_half0,
        h_gen_cos4PHI_all_half1, h_gen_cos4PHI_passReco_half1,
    }) {
        h->Write();
    }

    for (auto r : {
        resp_cos2PHI, resp_cos2PHI_half0, resp_cos2PHI_half1,
        resp_cos4PHI, resp_cos4PHI_half0, resp_cos4PHI_half1,
    }) {
        r.Write();
    }
    f->Close();
}
