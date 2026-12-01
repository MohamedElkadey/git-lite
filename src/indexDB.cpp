#include "lib.h"
#include "indexDB.h"
#include "config.h"
#include "sqlite3.h"

using namespace std;

string indexDB::getIndexPaht() {
    return indexDBPath;
}

bool indexDB::setindexDB() {
    if (!is_open())
        return false;
    char* error = nullptr;
    if (sqlite3_exec(dbIndex, indexSQL, nullptr, nullptr, &error) != SQLITE_OK) {
        cerr << error << '\n';
        sqlite3_free(error);
        return false;
    }
    if (sqlite3_exec(dbIndex, indexCreateSQL, nullptr, nullptr, &error) != SQLITE_OK) {
        cerr << error << '\n';
        sqlite3_free(error);
        return false;
    }
    return true;
}

bool indexDB::clearIndexDB() {
    return fl.clearFile(getIndexPaht());
}

bool indexDB::addFile(string hash, string path) {

    try {

        path = path_utils::stripMasterPrefix(path);

        auto& paths = mem[hash];

        if (find(paths.begin(), paths.end(), path) == paths.end()) {
            paths.push_back(path);
        }
        return true;
    }
    catch (const exception& e) {
        cerr << e.what() << '\n';
        return false;
    }
}
bool indexDB::insertFile() {

    if (!is_open() || mem.empty())
        return false;

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(dbIndex, insertSQL, -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    if (sqlite3_exec(dbIndex, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return false;
    }

    bool success = true;

    for (const auto& [hash, paths] : mem) {

        for (const auto& path : paths) {

            sqlite3_bind_text(stmt, 1, hash.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, path.c_str(), -1, SQLITE_TRANSIENT);

            if (sqlite3_step(stmt) != SQLITE_DONE) {
                success = false;
                break;
            }

            sqlite3_reset(stmt);
            sqlite3_clear_bindings(stmt);
        }

        if (!success)
            break;
    }

    sqlite3_finalize(stmt);

    if (!success) {
        sqlite3_exec(dbIndex, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    if (sqlite3_exec(dbIndex, "COMMIT;", nullptr, nullptr, nullptr) != SQLITE_OK) {
        sqlite3_exec(dbIndex, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    mem.clear();

    return true;
}


string indexDB::selectById(string id) {

    if (!is_open())
        return "";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(dbIndex, selectSQLById, -1, &stmt, nullptr) != SQLITE_OK)
        return "";

    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    string path;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* value = sqlite3_column_text(stmt, 0);

        if (value)
            path = reinterpret_cast<const char*>(value);
    }

    sqlite3_finalize(stmt);
    return path;
}

vector<string> indexDB::selectByHash(string hash) {

    vector<string> paths;

    if (!is_open())
        return paths;

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(dbIndex, selectSQLByHash, -1,
                           &stmt, nullptr) != SQLITE_OK) {
        return paths;
    }

    sqlite3_bind_text(stmt, 1, hash.c_str(), -1, SQLITE_TRANSIENT);

    int rc;

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        const unsigned char* value = sqlite3_column_text(stmt, 0);

        if (value)
            paths.emplace_back(reinterpret_cast<const char*>(value));
    }

    if (rc != SQLITE_DONE) {
        std::cerr << "SQLite error: "
                  << sqlite3_errmsg(dbIndex) << '\n';
    }

    sqlite3_finalize(stmt);

    return paths;
}

bool indexDB::exists(string& id) {

    if (!is_open())
        return false;

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(dbIndex, existSQL, -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    bool found = sqlite3_step(stmt) == SQLITE_ROW;

    sqlite3_finalize(stmt);

    return found;
}

bool indexDB::is_open() {
    return dbIndex != nullptr;
}

bool indexDB::open_connection() {

    if (!fl.checkExistOrCreate(getIndexPaht()))
        return false;

    return sqlite3_open(getIndexPaht().c_str(), &dbIndex) == SQLITE_OK;
}

indexDB::indexDB() {

    if (!open_connection()) {
        if (dbIndex)
            sqlite3_close(dbIndex);

        dbIndex = nullptr;
        return;
    }
    setindexDB();
}

indexDB::~indexDB() {

    if (dbIndex)
        sqlite3_close(dbIndex);

    dbIndex = nullptr;
}
