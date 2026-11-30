#pragma once
#include "asset.h"
#include "sqlite3.h"
using namespace std;

class indexDB
{
private:
    char* toChar(string str){
        char* result = new char[str.length() + 1];
        strcpy(result, str.c_str());
        return result;
    }
/* data */
    map<string,string>mem;
    const string indexDBPath = getPath(assetsMap.at(Asset::Index));
    const char* tableName = "tree";
    const char* indexSQL = toChar(
        "CREATE TABLE IF NOT EXISTS " + std::string(tableName) +
        " (id TEXT(128) PRIMARY KEY, path TEXT NOT NULL);"
    );
    const char* insertSQL =toChar(
        "INSERT OR REPLACE INTO "+ string(tableName)+" (id, path) VALUES (?, ?);"
    );
    const char* selectSQLById =toChar(
        "SELECT path FROM "+string(tableName)+" WHERE id = ?;"
    );
    const char* existSQL =toChar("SELECT 1 FROM tree WHERE id = ? LIMIT 1;");
    
    sqlite3* dbIndex = nullptr;
    string getIndexPaht();
    bool is_open();
    bool open_connection();
public:
    indexDB(/* args */);
    bool setindexDB();
    bool clearIndexDB();
    bool insertFile();
    bool addFile(string hash ,string path);
    string selectById(string id);
    bool exists(string& id);
    ~indexDB();
};
