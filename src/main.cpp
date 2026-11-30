#include "lib.h"
#include "gitstructure.h"
#include "BlobToDB.h"
using namespace std;



int main(int argc , char* argv[]){
    
    auto start = std::chrono::high_resolution_clock::now();
    
    if(argc == 1){
        gitstructure gt ;
        gt.init();
    }else{
        BlobToDB bti;
        bti.addFile(argv[1]);
    }
    
    
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end - start
    );
    cout<<duration.count()<<" milliseconds"<<"\n";
    return 0;
}

