#pragma once
#include "lib.h"
#include "Blob.h"
#include <string>
#include "indexDB.h"
class BlobToDB
{
private:
    Blob bl;
    indexDB indexFile ;
    fs::path root ;
public:
    BlobToDB(/* args */);
    bool addFile(string filePath);
    bool recoverFile(string hash);
    ~BlobToDB();
};