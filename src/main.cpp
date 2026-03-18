#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <filesystem>

#include "instance.h"
#include "utilities.h"
#include "timer.h"
#include "optimization.h"

namespace fs = std::filesystem;

/* PARAMETERS */

static std::string StartType = "random";
static std::string NeighborhoodType = "exchange";
static std::string PivotType = "first";
static std::string AlgorithmType = "";

static bool BatchMode = false;
static bool IncludeVND = false;

static std::string InstancesDir = "instances";
static std::string BestKnownPath = "best_known/best_known.txt";
static std::string OutCSV = "raw.csv";

static char *FileName = nullptr;

struct Summary{
    double sumDeviation = 0.0;
    double totalTime = 0.0;
    int count = 0;
};

/* PARSING */

static Neighborhood parseNeighborhood(const std::string& s){
    if(s=="transpose") return TRANSPOSE;
    if(s=="exchange") return EXCHANGE;
    if(s=="insert") return INSERT;
    fprintf(stderr,"Unknown neighborhood\n");
    exit(1);
}

static PivotRule parsePivot(const std::string& s){
    if(s=="first") return FIRST_IMPROVEMENT;
    if(s=="best") return BEST_IMPROVEMENT;
    fprintf(stderr,"Unknown pivot rule\n");
    exit(1);
}

/* READ BEST KNOWN */

static std::unordered_map<std::string,long long> readBestKnown(const std::string& path){

    std::unordered_map<std::string,long long> best;

    std::ifstream file(path);
    std::string line;

    while(std::getline(file,line)){
        if(line.empty()) continue;
        std::istringstream iss(line);
        std::string name;
        long long val;
        if(iss >> name >> val){
            best[name] = val;
        }
    }
    return best;
}

/* LIST INSTANCES */

static std::vector<std::string> listInstances(const std::string& dir){

    std::vector<std::string> files;

    for(auto & entry : fs::directory_iterator(dir)){
        if(entry.is_regular_file()){
            files.push_back(entry.path().string());
        }
    }
    std::sort(files.begin(),files.end());
    return files;
}

static std::string baseName(const std::string& path){
    fs::path p(path);
    return p.filename().string();
}

/* RUN ONE ALGORITHM */

struct RunResult{
    std::string instance;
    std::string start;
    std::string neighborhood;
    std::string pivot;
    std::string algo;

    long long cost;
    long long best_known;

    double deviation;
    double time;
};

static RunResult runOne(const std::string& instanceName,
                        const std::unordered_map<std::string,long long>& bestKnown,
                        const std::string& start,
                        const std::string& algo,
                        const std::string& neigh,
                        const std::string& pivot){

    RunResult r;

    r.instance = instanceName;
    r.start = start;
    r.algo = algo;
    r.neighborhood = neigh;
    r.pivot = pivot;

    long int *sol = (long int*)malloc(PSize*sizeof(long int));

    if(start=="cw"){
        createCWSolution(sol);
    }
    else{
        createRandomSolution(sol);
    }

    double t0 = elapsed_time(VIRTUAL);

    long long cost;

    if(algo=="VND1"){

        std::vector<Neighborhood> order = {TRANSPOSE,EXCHANGE,INSERT};
        cost = VND(sol,order);

    }
    else if(algo=="VND2"){

        std::vector<Neighborhood> order = {TRANSPOSE,INSERT,EXCHANGE};
        cost = VND(sol,order);

    }
    else{

        Neighborhood nb = parseNeighborhood(neigh);
        PivotRule pr = parsePivot(pivot);

        cost = localSearch(sol,nb,pr);
    }

    double t1 = elapsed_time(VIRTUAL);

    r.cost = cost;
    r.time = t1 - t0;
    auto it = bestKnown.find(instanceName);

    if(it != bestKnown.end()){
        r.best_known = it->second;
        r.deviation = 100.0*((double)(r.best_known-cost)/(double)r.best_known);
    }
    else{
        r.best_known = -1;
        r.deviation = 0;
    }

    free(sol);
    return r;
}

/* MAIN */

int main(int argc,char **argv){

    setbuf(stdout,NULL);

    /* CLI parsing */

    for(int i=1;i<argc;i++){

        if(strcmp(argv[i],"--batch")==0){
            BatchMode = true;
        }
        else if(strcmp(argv[i],"--include_vnd")==0){
            IncludeVND = true;
        }
        else if(strcmp(argv[i],"-i")==0){
            FileName = argv[++i];
        }    
        else if(strcmp(argv[i],"-s")==0){
            StartType = argv[++i];
        }
        else if(strcmp(argv[i],"-n")==0){
            NeighborhoodType = argv[++i];
        }
        else if(strcmp(argv[i],"-p")==0){
            PivotType = argv[++i];
        }
        else if(strcmp(argv[i],"-a")==0){
            AlgorithmType = argv[++i];
        }
    }

    auto bestKnown = readBestKnown(BestKnownPath);

    std::ofstream out(OutCSV);
    out<<"instance,start,neighborhood,pivot,algo,cost,best_known,deviation,time\n";

    std::unordered_map<std::string,Summary> summary;

    /* SINGLE RUN */

    if(!BatchMode){

        if(!FileName){
            printf("Usage:\n");
            printf("./lop -i instance -s random|cw -n transpose|exchange|insert -p first|best\n");
            printf("./lop -i instance -s cw -a vnd1|vnd2\n");
            return 0;
        }

        CostMat = readInstance(FileName);

        std::string instName = baseName(FileName);

        std::string algo = "LS";
        std::string neigh = NeighborhoodType;
        std::string piv = PivotType;

        if(AlgorithmType=="vnd1"){
            algo="VND1";
            neigh="-";
            piv="-";
        }

        if(AlgorithmType=="vnd2"){
            algo="VND2";
            neigh="-";
            piv="-";
        }

        RunResult r = runOne(instName,bestKnown,StartType,algo,neigh,piv);

        printf("Cost: %lld  Dev: %.3f%%  Time: %.4f\n",r.cost,r.deviation,r.time);

        out<<r.instance<<","<<r.start<<","<<r.neighborhood<<","<<r.pivot<<","<<r.algo<<","<<r.cost<<","<<r.best_known<<","<<r.deviation<<","<<r.time<<"\n";

        return 0;
    }

    /* BATCH MODE */

    std::vector<std::string> instances = listInstances(InstancesDir);

    struct AlgoConf{std::string start,algo,neigh,piv;};

    std::vector<AlgoConf> todo;

    for(auto s : {"random","cw"}){
        for(auto n : {"transpose","exchange","insert"}){
            for(auto p : {"first","best"}){
                todo.push_back({s,"LS",n,p});
            }
        }
    }
    if(IncludeVND){
        todo.push_back({"cw","VND1","-","-"});
        todo.push_back({"cw","VND2","-","-"});
    }

    start_timers();
    for(const auto& inst : instances){

        printf("\nInstance %s\n",inst.c_str());

        CostMat = readInstance(inst.c_str());
        std::string instName = baseName(inst);

        for(const auto& conf : todo){

            RunResult r = runOne(instName,bestKnown,
                                 conf.start,
                                 conf.algo,
                                 conf.neigh,
                                 conf.piv);

            out<<r.instance<<","<<r.start<<","<<r.neighborhood<<","<<r.pivot<<","<<r.algo<<","<<r.cost<<","<<r.best_known<<","<<r.deviation<<","<<r.time<<"\n";

            std::string key = r.start + "|" + r.algo + "|" + r.neighborhood + "|" + r.pivot;

            summary[key].sumDeviation += r.deviation;
            summary[key].totalTime += r.time;
            summary[key].count++;
        }
    }
    printf("\n FINAL SUMMARY\n");
    printf("%-35s %-12s %-12s\n", "Algorithm", "AvgDev(%)","TotalTime(s)");
    for(auto &it : summary){
        Summary s = it.second;
        double avgDev = s.sumDeviation / s.count;
        printf("%-35s %-12.3f %-12.3f\n", it.first.c_str(), avgDev, s.totalTime);
    }
    printf("\nRaw data written to raw.csv\n");

    return 0;
}