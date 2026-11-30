#pragma once
#include "Blob.h"
#include "indexDB.h"
#include <string>

class BlobToDB
{
private:
    Blob bl;
    indexDB indexFile;
public:
    BlobToDB(/* args */);
    bool addFile(string filePath);
    ~BlobToDB();
};