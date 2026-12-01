#include "lib.h"
#include "gitstructure.h"
#include "BlobToDB.h"
#include "Blob.h"
using namespace std;



int main(int argc , char* argv[]){
        BlobToDB bti;
    for(int i=0;i<argc;i++){
        cout<<argv[i]<<"\n";
    }
    auto start = std::chrono::high_resolution_clock::now();
    
    if(argc == 1){
        gitstructure gt ;
        gt.init();
    }else if(argc == 3 && (string)argv[1] == "add"){
        bti.addFile(argv[2]);
        
    }else if(argc == 3 && (string)argv[1] == "re"){
        bti.recoverFile((string)argv[2]);
        cout<<"i am here \n";
    }else if(argc == 2 && argv[1] == "re_all"){
        // bti.recoverFiles();
    }
    
    
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end - start
    );
    cout<<duration.count()<<" milliseconds"<<"\n";
    return 0;
}

