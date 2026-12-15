#include "JetCorrector.h"
#include "JetUncertainty.h"

#include <TChain.h>

#include <vector>

class tree {
    public:
        TChain *t; 
        TChain *hlt; 
        TChain *hi; 
        TChain *zdc;
        TChain *pf;
        TChain *gen;

        // Sequential counters 
        // Each one also passes all the previous ones
        // Calculated in passFilter() function
        Long64_t nEntries = 0;
        Long64_t nEntriesPassHLT = 0; // also PV and CC filters
        Long64_t nEntriesPassZDC = 0;
        Long64_t nEntriesPassJetNref = 0;
        Long64_t nEntriesPassJet1Pt = 0;
        Long64_t nEntriesPassJet2Pt = 0;
        Long64_t nEntriesPassJetKin = 0;
        Long64_t nEntriesPassJetID = 0;
        Long64_t nEntriesPassJetVM = 0;
        Long64_t nEntriesPassAddAct = 0;
        Long64_t nEntriesPassHF = 0; // also EC2
        Long64_t nEntriesPassRG = 0;
        Long64_t nEntriesPassAll = 0;
        
        // Rapidity gap variables to be reused
        // Calculated in calcRapGap() function
        bool passHFp = true;
        int iPF_HFp = -1;
        bool passHFm = true;
        int iPF_HFm = -1;

        bool passEC2p = true;
        int iPF_EC2p = -1;
        bool passEC2m = true;
        int iPF_EC2m = -1;

        double FRG_trk = -1;
        int iPF_FRG_trk = -1;
        double BRG_trk = -1;
        int iPF_BRG_trk = -1;

        double FRG = -1;
        int iPF_FRG = -1;
        double BRG = -1;
        int iPF_BRG = -1;

        // Noise thresholds [GeV]
        const double Ethr_HFp  = 9.5;
        const double Ethr_HFm  = 9.;
        const double Ethr_EC2p = 3.5;
        const double Ethr_EC2m = 3.5;
        const double Ethr_EC1p = 2.;   
        const double Ethr_EC1m = 1.5;   
        const double Ethr_BBp  = 3.;   
        const double Ethr_BBm  = 3.;   

        tree(TString="ak0PFJetAnalyzer/t");
        ~tree();

        std::vector<TString> fileNames;

        void Add(TString);
        void Init();
        Long64_t GetEntries();
        void GetEntry(Long64_t);
        bool passFilter(Long64_t, bool, bool, bool, bool, bool);
        bool passFilterRef(Long64_t, bool, bool, bool, bool, bool);
        bool passFilterGen(Long64_t, bool, bool, bool, bool, bool);
        void loadVetoMap(const std::string);
        bool passVetoMap(Float_t, Float_t);
        bool passJetID(Float_t, Int_t, Int_t, Int_t, Int_t, Int_t, Float_t, Float_t, Float_t, Float_t, Float_t);
        void loadJEC(const std::string);
        bool pass0n0n(Float_t, Float_t);
        bool pass0nXnOneSided(Float_t, Float_t);
        bool passXn0nOneSided(Float_t, Float_t);
        bool pass0nXnInclusive(Float_t, Float_t);
        bool passXnXn(Float_t, Float_t);
        bool pfIsCharged(Int_t id);
        void loadEth(const std::string);
        double pfEThreshold(double eta);
        void calcRapGap(Long64_t ientry, double detLim=5.0, double trkLim=3.0, double PFPtMin=0.5);
        void EntryCount();

        bool isMC = false;
        TH2D* hvetomap_;
        JetCorrector *JEC = nullptr;
        TH2D* h_Eth_;
        const static Int_t MAXJETS = 100;
        const double PS8 = 1.85749;
        const double PS12 = 1.70506;
        const double PS16 = 1.13695;
        const double PS20 = 1.00237;
        const double PS24 = 1.00002;

        // my variables
        Float_t corpt[MAXJETS];

        // jet analyzer variables
        Int_t run = 0;
        Int_t lumi = 0;
        Int_t evt = 0;
        Int_t nref = 0;
        Float_t rawpt[MAXJETS];
        Float_t jtpt[MAXJETS];
        Float_t jteta[MAXJETS];
        Float_t jtphi[MAXJETS];
        Float_t jtm[MAXJETS];
        Float_t jtPfCHF[MAXJETS];
        Float_t jtPfNHF[MAXJETS];
        Float_t jtPfCEF[MAXJETS];
        Float_t jtPfNEF[MAXJETS];
        Float_t jtPfMUF[MAXJETS];
        Int_t jtPfCHM[MAXJETS];
        Int_t jtPfNHM[MAXJETS];
        Int_t jtPfCEM[MAXJETS];
        Int_t jtPfNEM[MAXJETS];
        Int_t jtPfMUM[MAXJETS];

        Float_t refpt[MAXJETS];
        Float_t refeta[MAXJETS];
        Float_t refphi[MAXJETS];
        Float_t refm[MAXJETS];

        Int_t ngen = 0;
        Float_t genpt[MAXJETS];
        Float_t geneta[MAXJETS];
        Float_t genphi[MAXJETS];
        Float_t genm[MAXJETS];
        
        // event info variables
        Float_t weight = 0.;
        Float_t vz = -999.;

        // hlt variables
        Int_t HLT_HIL1NotBptxOR = -1;
        Int_t HLT_SingleJet8_NotMBHF2AND = -1;
        Int_t HLT_SingleJet12_NotMBHF2AND = -1;
        Int_t HLT_SingleJet16_NotMBHF2AND = -1;
        Int_t HLT_SingleJet20_NotMBHF2AND = -1;
        Int_t HLT_SingleJet24_NotMBHF2AND = -1;
        Int_t HLT_SingleJet28_NotMBHF2AND = -1;
        Int_t HLT_ZDC1nOr = -1;
        Int_t HLT_NotMBHF2AND = -1;
        Int_t HLT_ZeroBias = -1;
        Int_t HLT_ZeroBias_HighRateRAW = -1;
        Int_t HLT_UPC_ZeroBias = -1;
        Int_t HLT_UPC_ZeroBias_PixelTrack_LowPt = -1;
        Int_t HLT_UPC_ZeroBias_PixelTrack = -1;

        Int_t HLT_SingleJet8_NotMBHF2AND_presc_num = -1;
        Int_t HLT_SingleJet8_NotMBHF2AND_presc_denom = 1;
        Int_t HLT_SingleJet12_NotMBHF2AND_presc_num = -1;
        Int_t HLT_SingleJet12_NotMBHF2AND_presc_denom = 1;
        Int_t HLT_SingleJet16_NotMBHF2AND_presc_num = -1;
        Int_t HLT_SingleJet16_NotMBHF2AND_presc_denom = 1;
        Int_t HLT_SingleJet20_NotMBHF2AND_presc_num = -1;
        Int_t HLT_SingleJet20_NotMBHF2AND_presc_denom = 1;
        Int_t HLT_SingleJet24_NotMBHF2AND_presc_num = -1;
        Int_t HLT_SingleJet24_NotMBHF2AND_presc_denom = 1;
        Int_t HLT_SingleJet28_NotMBHF2AND_presc_num = -1;
        Int_t HLT_SingleJet28_NotMBHF2AND_presc_denom = 1;

        Int_t L1_SingleJet8_NotMBHF2AND_prescl = -1;
        Int_t L1_SingleJet12_NotMBHF2AND_prescl = -1;
        Int_t L1_SingleJet16_NotMBHF2AND_prescl = -1;
        Int_t L1_SingleJet20_NotMBHF2AND_prescl = -1;
        Int_t L1_SingleJet24_NotMBHF2AND_prescl = -1;
        Int_t L1_SingleJet28_NotMBHF2AND_prescl = -1;
        Int_t L1_NotMBHF2AND_prescl = -1;
        Int_t L1_ZeroBias = -1;

        // zdc variables
        Float_t sumPlus = 0.;
        Float_t sumMinus = 0.;

        // pf variables
        Int_t nPF = 0;
        std::vector<float> *pfPt = nullptr;
        std::vector<float> *pfEta = nullptr;
        std::vector<float> *pfPhi = nullptr;
        std::vector<float> *pfE = nullptr;
        std::vector<int>   *pfId = nullptr;

        // gen particle variables
        Int_t mult = 0;
        std::vector<float> *genPt = nullptr;
        std::vector<float> *genEta = nullptr;
        std::vector<float> *genPhi = nullptr;
        std::vector<float> *genChg = nullptr;
        std::vector<int>   *genId = nullptr;
};

// Constructor and destructor
tree::tree(TString treeName) {
    // jet tree can change name based on R
    t = new TChain(treeName);
    hlt = new TChain("hltanalysis/HltTree");
    hi = new TChain("hiEvtAnalyzer/HiTree");
    zdc = new TChain("zdcanalyzer/zdcrechit");
    pf = new TChain("particleFlowAnalyser/pftree");
    gen = new TChain("HiGenParticleAna/hi");
}    
tree::~tree() {
    if (t) delete t;   
    if (hlt) delete hlt;
    if (hi) delete hi;
    if (zdc) delete zdc;
    if (pf) delete pf;
    if (gen) delete gen;
    return;
}

// Class functions
void tree::Add(TString fileName) {
    fileNames.push_back(fileName);
}
void tree::Init() {
    if (!t) {
        std::cerr << "Error: TChain not initialized!" << std::endl;
        return;
    }
    if (fileNames.empty()) {
        std::cerr << "Error: No input files added!" << std::endl;
        return;
    }
    if (!fileNames[0].Contains("HIForward")&&!fileNames[0].Contains("HIEmptyBX")&&!fileNames[0].Contains("HIZeroBias")) isMC = true;

    // Check name for jet tree
    t->Add(fileNames[0]);
    TFile* f = TFile::Open(t->GetListOfFiles()->First()->GetTitle());
    for (auto jetName : {
        "ak0PFJetAnalyzer/t", 
        "ak4PFJetAnalyzer/t"
    }) {
        if (f->Get(jetName) != nullptr) t = new TChain(jetName);
    }
    f->Close();
    delete f;

    for (const auto& fileName : fileNames) {
        t->Add(fileName);
        hlt->Add(fileName);
        hi->Add(fileName);
        zdc->Add(fileName);
        pf->Add(fileName);
        if (isMC) gen->Add(fileName);
    }

    // force TChain to load the files
    nEntries = t->GetEntries(); 
    hlt->GetEntries();
    hi->GetEntries();
    zdc->GetEntries();
    pf->GetEntries();
    if (isMC) gen->GetEntries();
    std::cout << "Added " << nEntries << " entries from " << fileNames.size() << " files." << std::endl;

    // jet analyzer branches
    t->SetBranchAddress("run", &run);
    t->SetBranchAddress("lumi", &lumi);
    t->SetBranchAddress("evt", &evt);
    t->SetBranchAddress("nref", &nref);
    t->SetBranchAddress("rawpt", rawpt);
    t->SetBranchAddress("jtpt", jtpt);
    t->SetBranchAddress("jteta", jteta);
    t->SetBranchAddress("jtphi", jtphi);
    t->SetBranchAddress("jtm", jtm);
    t->SetBranchAddress("jtPfCHF", jtPfCHF);
    t->SetBranchAddress("jtPfNHF", jtPfNHF);
    t->SetBranchAddress("jtPfCEF", jtPfCEF);
    t->SetBranchAddress("jtPfNEF", jtPfNEF);
    t->SetBranchAddress("jtPfMUF", jtPfMUF);
    t->SetBranchAddress("jtPfCHM", jtPfCHM);
    t->SetBranchAddress("jtPfNHM", jtPfNHM);
    t->SetBranchAddress("jtPfCEM", jtPfCEM);
    t->SetBranchAddress("jtPfNEM", jtPfNEM);
    t->SetBranchAddress("jtPfMUM", jtPfMUM);

    if (isMC) {
        t->SetBranchAddress("refpt", refpt);
        t->SetBranchAddress("refeta", refeta);
        t->SetBranchAddress("refphi", refphi);
        t->SetBranchAddress("refm", refm);

        t->SetBranchAddress("ngen", &ngen);
        t->SetBranchAddress("genpt", genpt);
        t->SetBranchAddress("geneta", geneta);
        t->SetBranchAddress("genphi", genphi);
        t->SetBranchAddress("genm", genm);
    }
 
    // evt info branches
    hi->SetBranchAddress("vz", &vz);
    if (isMC) {
        hi->SetBranchAddress("weight", &weight);
    } else {
        weight = 1.0;
    }

    // hlt branches
    if (fileNames[0].Contains("HIEmptyBX")) hlt->SetBranchAddress("HLT_HIL1NotBptxOR_v10", &HLT_HIL1NotBptxOR);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet8_NotMBHF2AND_MaxPixelCluster50000_v2", &HLT_SingleJet8_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet12_NotMBHF2AND_MaxPixelCluster50000_v2", &HLT_SingleJet12_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet16_NotMBHF2AND_MaxPixelCluster50000_v2", &HLT_SingleJet16_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet20_NotMBHF2AND_MaxPixelCluster50000_v2", &HLT_SingleJet20_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet24_NotMBHF2AND_MaxPixelCluster50000_v2", &HLT_SingleJet24_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet28_NotMBHF2AND_MaxPixelCluster50000_v2", &HLT_SingleJet28_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_ZDC1nOR_MinPixelCluster400_MaxPixelCluster10000_v8", &HLT_ZDC1nOr);
    hlt->SetBranchAddress("HLT_HIUPC_NotMBHF2_v1", &HLT_NotMBHF2AND);
    hlt->SetBranchAddress("HLT_HIUPC_ZeroBias_MinPixelCluster400_MaxPixelCluster10000_v8", &HLT_UPC_ZeroBias);
    hlt->SetBranchAddress("HLT_HIUPC_ZeroBias_SinglePixelTrackLowPt_MaxPixelCluster400_v8", &HLT_UPC_ZeroBias_PixelTrack_LowPt);
    hlt->SetBranchAddress("HLT_HIUPC_ZeroBias_SinglePixelTrack_MaxPixelTrack_v8", &HLT_UPC_ZeroBias_PixelTrack);
    if (fileNames[0].Contains("HIZeroBias")) {
        hlt->SetBranchAddress("HLT_HIZeroBias_HighRateRAW_v1", &HLT_ZeroBias_HighRateRAW);
        hlt->SetBranchAddress("HLT_HIZeroBias_v10", &HLT_ZeroBias);
        hlt->SetBranchAddress("L1_ZeroBias", &L1_ZeroBias);
    }

    hlt->SetBranchAddress("HLT_HIUPC_SingleJet8_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleNumerator", &HLT_SingleJet8_NotMBHF2AND_presc_num);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet12_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleNumerator", &HLT_SingleJet12_NotMBHF2AND_presc_num);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet16_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleNumerator", &HLT_SingleJet16_NotMBHF2AND_presc_num);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet20_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleNumerator", &HLT_SingleJet20_NotMBHF2AND_presc_num);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet24_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleNumerator", &HLT_SingleJet24_NotMBHF2AND_presc_num);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet28_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleNumerator", &HLT_SingleJet28_NotMBHF2AND_presc_num);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet8_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleDenominator", &HLT_SingleJet8_NotMBHF2AND_presc_denom);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet12_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleDenominator", &HLT_SingleJet12_NotMBHF2AND_presc_denom);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet16_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleDenominator", &HLT_SingleJet16_NotMBHF2AND_presc_denom);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet20_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleDenominator", &HLT_SingleJet20_NotMBHF2AND_presc_denom);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet24_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleDenominator", &HLT_SingleJet24_NotMBHF2AND_presc_denom);
    hlt->SetBranchAddress("HLT_HIUPC_SingleJet28_NotMBHF2AND_MaxPixelCluster50000_v2_PrescaleDenominator", &HLT_SingleJet28_NotMBHF2AND_presc_denom);

    hlt->SetBranchAddress("L1_SingleJet8_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_SingleJet8_NotMBHF2AND_prescl);
    hlt->SetBranchAddress("L1_SingleJet12_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_SingleJet12_NotMBHF2AND_prescl);
    hlt->SetBranchAddress("L1_SingleJet16_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_SingleJet16_NotMBHF2AND_prescl);
    hlt->SetBranchAddress("L1_SingleJet20_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_SingleJet20_NotMBHF2AND_prescl);
    hlt->SetBranchAddress("L1_SingleJet24_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_SingleJet24_NotMBHF2AND_prescl);
    hlt->SetBranchAddress("L1_SingleJet28_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_SingleJet28_NotMBHF2AND_prescl);
    hlt->SetBranchAddress("L1_NotMinimumBiasHF2_AND_BptxAND_Prescl", &L1_NotMBHF2AND_prescl);

    // zdc branches
    zdc->SetBranchAddress("sumPlus", &sumPlus);
    zdc->SetBranchAddress("sumMinus", &sumMinus);

    // pf branches
    pf->SetBranchAddress("nPF", &nPF);
    pf->SetBranchAddress("pfPt", &pfPt);
    pf->SetBranchAddress("pfEta", &pfEta);
    pf->SetBranchAddress("pfPhi", &pfPhi);
    pf->SetBranchAddress("pfE", &pfE);
    pf->SetBranchAddress("pfId", &pfId);

    // gen particle branches
    if (isMC) {
        gen->SetBranchAddress("mult", &mult);
        gen->SetBranchAddress("pt", &genPt);
        gen->SetBranchAddress("eta", &genEta);
        gen->SetBranchAddress("phi", &genPhi);
        gen->SetBranchAddress("pdg", &genId);
        gen->SetBranchAddress("chg", &genChg);
    }

    // PF energy thresholds
    loadEth("/u/user/lidakal/UPC2023/upcJetAnalysis/analyses/dijet/histos/hiemptybx_16Jan2024_noFilter_Eth.root");

    // JEC
    loadJEC("/u/user/lidakal/UPC2023/CMSSW_13_2_15_OLD/src/PhysicsJetEnergyCorrection/MCTruthStudies/21153_ParallelizationWithCondor/FilesMyFunction_beamAPlusB_Pthat8_26EtaBins_relrsp0to3_allCones_noEventVetoModifiedJetID/ak4pf/ParallelMC_L2Relative_AK4PF.txt");

    // Veto map
    loadVetoMap("/u/user/lidakal/UPC2023/upcJetAnalysis/analyses/common/vetomaps/Summer23BPixPrompt23_RunD_v0.root");    
}
Long64_t tree::GetEntries() {
    return t->GetEntries();
}
void tree::GetEntry(Long64_t ientry) {
    t->GetEntry(ientry);
    hlt->GetEntry(ientry);
    hi->GetEntry(ientry);
    zdc->GetEntry(ientry);
    pf->GetEntry(ientry);
    if (isMC) gen->GetEntry(ientry);

    if (nref>MAXJETS) {
        std::cout << "WARNING: nref="<<nref << std::endl;
        nref=MAXJETS;
    }

    // calculate corrected pt
    if (JEC) {
        for (Int_t ijet = 0; ijet < nref; ijet++) {
            JEC->SetJetPT(rawpt[ijet]);
            JEC->SetJetEta(jteta[ijet]);
            JEC->SetJetPhi(jtphi[ijet]);
            corpt[ijet] = JEC->GetCorrectedPT();
            // jtpt[ijet] = corpt[ijet];
        }
    }
    


    // renew values from previous event
    passHFp = true;
    iPF_HFp = -1;
    passHFm = true;
    iPF_HFm = -1;

    passEC2p = true;
    iPF_EC2p = -1;
    passEC2m = true;
    iPF_EC2m = -1;

    FRG_trk = -1;
    iPF_FRG_trk = -1;
    BRG_trk = -1;
    iPF_BRG_trk = -1;

    FRG = -1;
    iPF_FRG = -1;
    BRG = -1;
    iPF_BRG = -1;
}

// double tree::pfEThreshold(double eta)
// {
//     if (eta >= 3.0)  return Ethr_HFp;    // HF+  [3.0, 5.0]
//     if (eta >= 2.5)  return Ethr_EC2p;   // EC2+ [2.5, 3.0)
//     if (eta >= 1.3)  return Ethr_EC1p;   // EC1+ [1.3, 2.5)
//     if (eta >= 0.0)  return Ethr_BBp;    // BB+  [0.0, 1.3)
//     if (eta >= -1.3) return Ethr_BBm;    // BB-  [-1.3, 0.0)
//     if (eta >= -2.5) return Ethr_EC1m;   // EC1- [-2.5, -1.3)
//     if (eta >= -3.0) return Ethr_EC2m;   // EC2- [-3.0, -2.5)
//     return Ethr_HFm;                     // HF-  [-5.0, -3.0)
// }

// thresholds for neutral candidates
double tree::pfEThreshold(double eta)
{
    int ibin = h_Eth_->GetXaxis()->FindBin(eta);
    double Eth = h_Eth_->GetBinContent(ibin);

    // additional cuts for spikes in MC 
    if ((std::abs(eta)>1.2) && (std::abs(eta)<1.5)) Eth = 7.;
    if ((std::abs(eta)>2.3) && (std::abs(eta)<3)) Eth = 10.;

    return Eth;
}

void tree::calcRapGap(Long64_t ientry, double detLim=5.0, double trkLim=3.0, double PFPtMin=0.5) {
    
    GetEntry(ientry); // renew RG values from previous event inside GetEntry()
    
    for (int i=0; i<nPF; i++) {
        double pfeta = pfEta->at(i);
        double pfe = pfE->at(i);
        double pfpt = pfPt->at(i);
        int    pfid = pfId->at(i);
        bool   pfch = pfIsCharged(pfid);

        // HF cuts
        if (pfeta > 3.) {
            if (iPF_HFp < 0) iPF_HFp = i;
            if ((pfe > pfE->at(iPF_HFp))) iPF_HFp = i;
            if (pfe > Ethr_HFp) passHFp = false;
        }
        if (pfeta < -3.) {
            if (iPF_HFm < 0) iPF_HFm = i;
            if (pfe > pfE->at(iPF_HFm)) iPF_HFm = i;
            if (pfe > Ethr_HFm) passHFm = false;
        }

        // EC2 cuts 
        if ((pfeta < 3.) && (pfeta > 2.5)) {
            if (iPF_EC2p < 0) iPF_EC2p = i;
            if (pfe > pfE->at(iPF_EC2p)) iPF_EC2p = i;
            if (pfeta > Ethr_EC2p) passEC2p = false;
        }
        if ((pfeta > -3.) && (pfeta < -2.5)) {
            if (iPF_EC2m < 0) iPF_EC2m = i;
            if (pfe > pfE->at(iPF_EC2m)) iPF_EC2m = i;
            if (pfeta > Ethr_EC2m) passEC2m = false;
        }

        // RG in full detector (charged pT>0.5, neutral E>Ethr)
        double maxEta_forward = (iPF_FRG >= 0) ? pfEta->at(iPF_FRG) : -detLim; // look for -detLim -> +detLim for the rightmost candidate
        double maxEta_backward = (iPF_BRG >= 0) ? pfEta->at(iPF_BRG) : +detLim; // look for +detLim -> -detLim for the leftmost candidate
        if ((pfch && (pfpt > PFPtMin)) 
        || ((!pfch) && (pfe > pfEThreshold(pfeta)))) {
            if (pfeta > maxEta_forward) iPF_FRG = i;
            if (pfeta < maxEta_backward) iPF_BRG = i;
        }

        // RG in tracker (charged only, pT > 0.2 GeV)
        double maxEta_forward_tracker = (iPF_FRG_trk >= 0) ? pfEta->at(iPF_FRG_trk) : -trkLim; // look from -trkLim -> +trkLim
        double maxEta_backward_tracker = (iPF_BRG_trk >= 0) ? pfEta->at(iPF_BRG_trk) : +trkLim; // look from +trkLim -> -trkLim
        if (pfch && (std::abs(pfeta) < trkLim) && (pfpt > PFPtMin)) {
            if (pfeta > maxEta_forward_tracker) iPF_FRG_trk = i;
            if (pfeta < maxEta_backward_tracker) iPF_BRG_trk = i;
        }
    }

    // RG in full detector
    double maxEta_forward = (iPF_FRG >= 0) ? pfEta->at(iPF_FRG) : -detLim;
    double maxEta_backward = (iPF_BRG >= 0) ? pfEta->at(iPF_BRG) : +detLim;
    if ((iPF_FRG < 0) || (iPF_BRG < 0)) 
        std::cout << "Warning: No PF candidates found in full detector for entry " << ientry << std::endl;
    FRG = detLim - maxEta_forward;
    BRG = detLim + maxEta_backward;

    // RG in tracker
    double maxEta_forward_tracker = (iPF_FRG_trk >= 0) ? pfEta->at(iPF_FRG_trk) : -trkLim;
    double maxEta_backward_tracker = (iPF_BRG_trk >= 0) ? pfEta->at(iPF_BRG_trk) : +trkLim;
    if ((iPF_FRG_trk < 0) || (iPF_BRG_trk < 0)) 
        std::cout << "Warning: No PF candidates found in tracker for entry " << ientry << std::endl;
    FRG_trk = trkLim - maxEta_forward_tracker;
    BRG_trk = trkLim + maxEta_backward_tracker;
}

bool tree::passFilter(Long64_t ientry, bool hltcond=true, bool zdccond=true, bool dijetcond=true, bool activitycond=true, bool rapgapcond=true) {
    // std::cout << "Filtering entry " << ientry << std::endl;
    GetEntry(ientry);
    
    // hlt
    if (hltcond) {
        if (isMC) {
            if (HLT_SingleJet8_NotMBHF2AND==0) return false;
        } else {
            if (HLT_SingleJet28_NotMBHF2AND==1) weight = 1.;
            else if (HLT_SingleJet24_NotMBHF2AND==1) weight = 1.;
            else if (HLT_SingleJet20_NotMBHF2AND==1) weight = 1.;
            else if (HLT_SingleJet16_NotMBHF2AND==1) weight = 1.; // EDITED FOR TEST
            else if (HLT_SingleJet12_NotMBHF2AND==1) weight = 1.; // EDITED FOR TEST
            else if (HLT_SingleJet8_NotMBHF2AND==1) weight = PS8; // EDITED FOR TEST
            else return false;
        }
        // if (HLT_ZDC1nOr) return false;
        // std::cout << "\tHLT passed" << std::endl;
        nEntriesPassHLT++;
    }
    
    // zdc cuts for 0n0n
    if (zdccond) {
        if (!isMC) {
            if (!pass0n0n(sumPlus, sumMinus)) return false;
            // if (!pass0nXnInclusive(sumPlus, sumMinus)) return false;
            // if (!pass0nXnOneSided(sumPlus, sumMinus)) return false;
            // if (!passXn0nOneSided(sumPlus, sumMinus)) return false;
            // if (!passXnXn(sumPlus, sumMinus)) return false;
        }
        nEntriesPassZDC++;
    }    
    
    // dijet selections
    double etamax = 1.;
    if (dijetcond) {
        if (nref < 2) return false;
        nEntriesPassJetNref++;
        if (jtpt[0] < 30) return false;
        nEntriesPassJet1Pt++;
        if (jtpt[1] < 20) return false;
        nEntriesPassJet2Pt++;
        if (std::abs(jteta[0]) > etamax || std::abs(jteta[1]) > etamax) return false;
        nEntriesPassJetKin++;
        for (Int_t ijet=0; ijet<2; ijet++) {
            // jet kinematics
            // std::cout << "\tPassed dijet kinematics, nref=" << nref << std::endl;
            // jet id selections
            if (!passJetID(jteta[ijet], 
                jtPfCHM[ijet], jtPfNHM[ijet], jtPfCEM[ijet], jtPfNEM[ijet], jtPfMUM[ijet], 
                jtPfCHF[ijet], jtPfNHF[ijet], jtPfCEF[ijet], jtPfNEF[ijet], jtPfMUF[ijet])
            ) return false;
            // std::cout << "Passed jet ID" << std::endl;
            // jet veto map
            if (!passVetoMap(jteta[ijet], jtphi[ijet])) return false;
            
            // std::cout << "Passed jet veto map" << std::endl;
        }
        nEntriesPassJetID++;
        nEntriesPassJetVM++;
    }

    // additional activiy
    if (activitycond) {
        if (nref>2 
            // && passJetID(jteta[2], 
            //     jtPfCHM[2], jtPfNHM[2], jtPfCEM[2], jtPfNEM[2], jtPfMUM[2], 
            //     jtPfCHF[2], jtPfNHF[2], jtPfCEF[2], jtPfNEF[2], jtPfMUF[2])
            // && passVetoMap(jteta[2], jtphi[2])
            && std::abs(jteta[2]) < etamax
            && jtpt[2] > 20) return false;
        // add veto for tracks in forward w pt>6
        // std::cout << "\tAdditional activity passed" << std::endl;
        nEntriesPassAddAct++;
    }

    // rapidity gap
    if (rapgapcond) {
        double lim = 5.0;
        double trklim = 3.;
        double ptmin = 0.5;
        calcRapGap(ientry, lim, trklim, ptmin);

        // HF + EC2 cuts
        // if (FRG_trk>BRG_trk) {
        //     if (!passHFp) return false;
        //     // if (!passEC2p) return false;
        // } else {
        //     if (!passHFm) return false;
        //     // if (!passEC2m) return false;
        // }
        // // if (!passHFp) return false;
        // // if (!passHFm) return false;
        // nEntriesPassHF++;

        // Tracker RG
        // if (FRG_trk>BRG_trk) {
        //     if (FRG_trk<1.2) return false;
        // } else {
        //     if (BRG_trk<1.2) return false;
        // }
        // nEntriesPassRG++;

        // Total RG
        double minrg = 2.; // equiv. to HF cut
        if ((FRG>BRG) && FRG<minrg) return false;
        if ((FRG<BRG) && BRG<minrg) return false;
        nEntriesPassRG++;
    }

    nEntriesPassAll++;
    // std::cout << "\tAll selections passed for entry " << ientry << std::endl;
    return true;
}
bool tree::passFilterRef(Long64_t ientry, bool hltcond=true, bool zdccond=true, bool dijetcond=true, bool activitycond=true, bool rapgapcond=true) {
    // std::cout << "Filtering entry " << ientry << std::endl;
    GetEntry(ientry);
    
    // hlt
    if (hltcond) {
        if (isMC) {
            if (HLT_SingleJet8_NotMBHF2AND==0) return false;
        } else {
            std::cout << "Warning: You have given a DATA file to passFilterRef" << std::endl;
        }
        // if (HLT_ZDC1nOr) return false;
    }
    
    // zdc cuts for 0n0n : irrelevant for ref
    if (zdccond) {
        if (!isMC) {
            if (!pass0n0n(sumPlus, sumMinus)) return false;
        }
    }    
    
    // dijet selections
    if (dijetcond) {
        if (nref < 2) return false;
        if (refpt[0] < 30) return false;
        if (refpt[1] < 20) return false;
        for (Int_t ijet=0; ijet<2; ijet++) {
            // jet kinematics
            if (std::abs(refeta[ijet]) > 1.) return false;
            // std::cout << "\tPassed dijet kinematics, nref=" << nref << std::endl;
            // jet id selections
            // if (!passJetID(jteta[ijet], 
            //     jtPfCHM[ijet], jtPfNHM[ijet], jtPfCEM[ijet], jtPfNEM[ijet], jtPfMUM[ijet], 
            //     jtPfCHF[ijet], jtPfNHF[ijet], jtPfCEF[ijet], jtPfNEF[ijet], jtPfMUF[ijet])
            // ) return false;
            // std::cout << "Passed jet ID" << std::endl;
            // jet veto map
            // if (!passVetoMap(refeta[ijet], refphi[ijet])) return false;
            
            // std::cout << "Passed jet veto map" << std::endl;
        }
    }

    // additional activiy
    if (activitycond) {
        if (nref>2 
            // && passJetID(jteta[2], 
            //     jtPfCHM[2], jtPfNHM[2], jtPfCEM[2], jtPfNEM[2], jtPfMUM[2], 
            //     jtPfCHF[2], jtPfNHF[2], jtPfCEF[2], jtPfNEF[2], jtPfMUF[2])
            // && passVetoMap(jteta[2], jtphi[2])
            && std::abs(refeta[2]) < 1. 
            && refpt[2] > 20) return false;
        // add veto for tracks in forward w pt>6
        // std::cout << "\tAdditional activity passed" << std::endl;
    }

    // rapidity gap
    if (rapgapcond) {
        // TODO: Would need to do this on collection of gen particles (HiGenParticleAna/hi)
        // HF + EC2 cuts
        // if (FRG_trk>BRG_trk) {
        //     if (!passHFp) return false;
        //     if (!passEC2p) return false;
        // } else {
        //     if (!passHFm) return false;
        //     if (!passEC2m) return false;
        // }

        // Tracker RG
        // if (FRG_trk>BRG_trk) {
        //     if (FRG_trk<1.2) return false;
        // } else {
        //     if (BRG_trk<1.2) return false;
        // }
    }

    // std::cout << "\tAll selections passed for entry " << ientry << std::endl;
    return true;
}

bool tree::passFilterGen(Long64_t ientry, bool hltcond=true, bool zdccond=true, bool dijetcond=true, bool activitycond=true, bool rapgapcond=true) {
    // std::cout << "Filtering entry " << ientry << std::endl;
    if (!isMC) {
        std::cout << "Warning: You have given a DATA file to passFilter" << std::endl;
        return false;
    }
    GetEntry(ientry);
    
    if (hltcond) {
        // no hlt cuts at gen
    }
    if (zdccond) {
        // no zdc cuts at gen
    }    
    if (dijetcond) {
        if (ngen < 2) return false;
        if (genpt[0] < 30) return false;
        if (genpt[1] < 20) return false;
        for (Int_t ijet=0; ijet<2; ijet++) {
            if (std::abs(geneta[ijet]) > 1.) return false;
            // no jet ID or VM at gen
            // if (!passVetoMap(geneta[ijet], genphi[ijet])) return false;
            // std::cout << "Passed jet veto map" << std::endl;
        }
    }
    if (activitycond) {
        if (ngen>2 
            && std::abs(geneta[2]) < 1.
            && genpt[2] > 20) return false;
        // std::cout << "\tAdditional activity passed" << std::endl;
    }
    if (rapgapcond) {
        // no rapidity gap at gen
    }
    // std::cout << "\tAll gen selections passed for entry " << ientry << std::endl;
    return true;
}

// function from Nick
void tree::loadVetoMap(const std::string VetoMapPath) {
    TFile *fvm = TFile::Open(VetoMapPath.c_str(),"read");
    if(!fvm){throw std::runtime_error("Error: Could not open Jet Veto Map file: " + VetoMapPath);}
    TH2D *hvetomap = (TH2D*)fvm->Get("jetvetomap_all");
    if(!hvetomap){throw std::runtime_error("Error: Veto Map histogram 'jetvetomap_all' not in file");}
    hvetomap_ = (TH2D*)hvetomap->Clone("hvetomap_");
    hvetomap_->SetDirectory(0);
    fvm->Close();

    // showing that the veto map was obtained
    std::cout << "\033[1;32m\nLoaded Jet Veto Map from: " << VetoMapPath << "\033[0m" << std::endl;
}

void tree::loadJEC(const std::string JECPath) {
    std::vector<std::string> jec_files = {JECPath};
    JEC = new JetCorrector(jec_files);
    if (!JEC) { throw std::runtime_error("Error: Could not JEC file: " + JECPath);}
    std::cout << "\033[1;32m\nLoaded Jet Energy Corrections from: " << JECPath << "\033[0m" << std::endl;
}

void tree::loadEth(const std::string EthPath) {
    TFile *f = TFile::Open(EthPath.c_str(),"read");
    if(!f){throw std::runtime_error("Error: Could not open Eth file: " + EthPath);}
    TH2D *h_n_Eth = (TH2D*)f->Get("h_n_Eth");
    if(!h_n_Eth){throw std::runtime_error("Error: h_n_Eth histogram not in file");}
    h_Eth_ = (TH2D*)h_n_Eth->Clone("h_Eth_");
    h_Eth_->SetDirectory(0);
    f->Close();

    // showing that the veto map was obtained
    std::cout << "\033[1;32m\nLoaded h_n_Eth from: " << EthPath << "\033[0m" << std::endl;
}

bool tree::pass0n0n(Float_t sumPlus, Float_t sumMinus) {
    return (sumPlus < 1100 && sumMinus < 1000);
}

bool tree::pass0nXnOneSided(Float_t sumPlus, Float_t sumMinus) {
    return (sumPlus > 1100 && sumMinus < 1000);
}

bool tree::passXn0nOneSided(Float_t sumPlus, Float_t sumMinus) {
    return (sumPlus < 1100 && sumMinus > 1000);
}

bool tree::pass0nXnInclusive(Float_t sumPlus, Float_t sumMinus) {
    return (pass0nXnOneSided(sumPlus, sumMinus) || passXn0nOneSided(sumPlus, sumMinus));
}

bool tree::passXnXn(Float_t sumPlus, Float_t sumMinus) {
    return (sumPlus > 1100 && sumMinus > 1000);
}

bool tree::passVetoMap(Float_t eta, Float_t phi) {
    if (!hvetomap_) throw std::runtime_error("Error: Veto map not loaded!");
    Double_t vetomapval = hvetomap_->GetBinContent(hvetomap_->FindBin(eta, phi));
    return (vetomapval == 0);
}

bool tree::pfIsCharged(Int_t id) {
    if ((id > 0) && (id < 4)) return true;
    return false;
}

bool tree::passJetID(Float_t eta, Int_t CHM, Int_t NHM, Int_t CEM, Int_t NEM, Int_t MUM, Float_t CHF, Float_t NHF, Float_t CEF, Float_t NEF, Float_t MUF) {
    // info: https://cms-talk.web.cern.ch/t/updated-jet-selection-criterion-for-jet-veto-map/130527
    // info: https://twiki.cern.ch/twiki/bin/viewauth/CMS/JetID13p6TeV, 2023 BCD, AK4CHS
    Int_t n_c = CHM + NHM + MUM;
    Int_t n_n = CEM + NEM;
    Int_t n_all = n_c + n_n;
    if (std::abs(eta) <= 2.6) {
        if ((n_all<2) || (n_c<1)) return false;
        if ((NHF>0.99) || (CHF<0.01) || (CEF>0.8) || (NEF>0.9) || (MUF>0.8)) return false;
    } else if (std::abs(eta) <= 2.7) {
        if (n_c<1) return false;
        if ((NHF>0.9) || (NEF>0.99) || (CEF>0.8) || (MUF>0.8)) return false;
    } else if (std::abs(eta) <= 3.0) {
        if (n_n<2) return false;
        if ((NHF>0.99) || (NEF>0.99)) return false;
    } else if (std::abs(eta) <= 5.0) {
        if (n_n<11) return false;
        if (NEF>0.4) return false;
    }
    return true;
}

void tree::EntryCount() {
    std::cout << "Total entries: " << nEntries << std::endl;
    std::cout << "Entries passing HLT: " << nEntriesPassHLT << std::endl;
    std::cout << "Entries passing ZDC: " << nEntriesPassZDC << std::endl;
    std::cout << "Entries passing Jet nref: " << nEntriesPassJetNref << std::endl;
    std::cout << "Entries passing Jet pt1: " << nEntriesPassJet1Pt << std::endl;
    std::cout << "Entries passing Jet pt2: " << nEntriesPassJet2Pt << std::endl;
    std::cout << "Entries passing Jet Kinematics: " << nEntriesPassJetKin << std::endl;
    std::cout << "Entries passing Jet ID: " << nEntriesPassJetID << std::endl;
    std::cout << "Entries passing Jet Veto Map: " << nEntriesPassJetVM << std::endl;
    std::cout << "Entries passing Additional Activity: " << nEntriesPassAddAct << std::endl;
    std::cout << "Entries passing HF: " << nEntriesPassHF << std::endl;
    std::cout << "Entries passing RG: " << nEntriesPassRG << std::endl;
    std::cout << "Entries passing all: " << nEntriesPassAll << std::endl;
}