#include "BlobToDB.h"
#include "lib.h"
#include "Blob.h"
#include "indexDB.h"

bool BlobToDB::recoverFile(string hash) {
    vector<string> paths = indexFile.selectByHash(hash);

    try {
        for (const string& s : paths) {
            if (!bl.getFromBlob(hash, s)) {
                return false;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return false;
    }

    return true;
}

bool BlobToDB::addFile(string filePath){
    if(!fl.checkFileExist(filePath))
        return false;
    string hash = bl.create(filePath);
    if(hash.empty())
        return false;
    try
    {
        if(indexFile.addFile(hash,filePath))
            return indexFile.insertFile();
        return false;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return false;
    }
     
}


BlobToDB::BlobToDB(/* args */)
{
    
}

BlobToDB::~BlobToDB()
{
}
