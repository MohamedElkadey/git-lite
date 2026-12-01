
#pragma once

#include "asset.h"
#include "sqlite3.h"

#include <cstring>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

class indexDB
{
private:
    char* toChar(string str) {
        char* result = new char[str.length() + 1];
        strcpy(result, str.c_str());
        return result;
    }

    map<string, vector<string>> mem;

    const string indexDBPath = getPath(assetsMap.at(Asset::Index));
    const char* tableName = "tree";

    const char* indexSQL = toChar(
        "CREATE TABLE IF NOT EXISTS " + string(tableName) +
        " (id INTEGER PRIMARY KEY, hash TEXT(128), path TEXT UNIQUE NOT NULL);"
    );

    const char* indexCreateSQL = toChar(
        "CREATE INDEX IF NOT EXISTS idx_hash ON " +
        string(tableName) + "(hash);"
    );

    const char* insertSQL = toChar(
        "INSERT INTO " + string(tableName) +
        " (hash, path) VALUES (?, ?);"
    );

    const char* selectSQLByHash = toChar(
        "SELECT path FROM " + string(tableName) +
        " WHERE hash = ?;"
    );

    const char* selectSQLById = toChar(
        "SELECT path FROM " + string(tableName) +
        " WHERE id = ? LIMIT 1;"
    );

    const char* existSQL =
        "SELECT 1 FROM tree WHERE id = ? LIMIT 1;";

    sqlite3* dbIndex = nullptr;

    string getIndexPaht();
    bool is_open();
    bool open_connection();

public:
    indexDB();

    bool setindexDB();
    bool clearIndexDB();
    bool insertFile();

    bool addFile(string hash, string path);

    string selectById(string id);

    vector<string> selectByHash(string hash);

    bool exists(string& id);

    ~indexDB();
};
