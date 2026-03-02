#include <chrono>
#include <cstddef>
#include <iostream>
#include "../sqlite/sqlite3.h"
#include <stdexcept>
#include <vector>

import meta;

namespace {
    constexpr std::size_t DB_SIZE{ static_cast<std::size_t>(10e4) };

    int executeSQL(sqlite3* db, const std::string& sql) {
        char* errMsg = nullptr;
        int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL ERROR: " << errMsg << std::endl;
            sqlite3_free(errMsg);
        }
        return rc;
    }

    void generate_users(sqlite3* db, std::size_t n) {
        executeSQL(db, "BEGIN TRANSACTION;");
        for (std::size_t i{}; i != n; ++i) {
            std::string name = "User" + std::to_string(i);
            std::string email = "user" + std::to_string(i) + "@example.com";
            std::string username = "username" + std::to_string(i);

            std::string insertSQL =
                "INSERT INTO users (name, email, username) VALUES ('" + name + "', '" + email + "', '" + username + "');";

            int rc = executeSQL(db, insertSQL);
            if (rc != SQLITE_OK) {
                std::cerr << "Cannot put user" << i << " to DB\n";
            }
        }
        executeSQL(db, "COMMIT;");
    }

    void fill_db(sqlite3* db) {
        std::string createTableSQL = "CREATE TABLE IF NOT EXISTS users ("
            "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  name TEXT NOT NULL,"
            "  email TEXT NOT NULL,"
            "  username TEXT NOT NULL"
            ");";

        int rc = executeSQL(db, createTableSQL);
        if (rc != SQLITE_OK) {
            sqlite3_close(db);
            return;
        }
        generate_users(db, DB_SIZE);
    }

    class User {
    private:
        sqlite3* db_;
        int id_;

        std::string name_;
        std::string email_;
        std::string username_;

        void loadDataFromDB() {
            const char* sql = "SELECT name, email, username FROM users WHERE id = ?;";

            sqlite3_stmt* stmt = nullptr;
            if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
                throw std::runtime_error{ "Cannot prepare sqlite statement" };
            }

            if (sqlite3_bind_int(stmt, 1, id_) != SQLITE_OK) {
                sqlite3_finalize(stmt);
                throw std::runtime_error{ "Cannot bind ID to the parameter of statement" };
            }

            int rc = sqlite3_step(stmt);
            if (rc == SQLITE_ROW) {
                name_ = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                email_ = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                username_ = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            }
            else if (rc == SQLITE_DONE) {
                throw std::runtime_error{ "Cannot get user by id" };
            }
            else {
                throw std::runtime_error{ "Generic SQL error" };
            }

            sqlite3_finalize(stmt);
        }

    public:
        User(sqlite3* db, int id) : db_(db), id_(id) { loadDataFromDB(); }
        User(const User& rhs) : db_(rhs.db_), id_(rhs.id_), name_{ rhs.name() }, email_{ rhs.email() }, username_{ rhs.username() } {}

        const std::string& name() const { return name_; }
        const std::string& email() const { return email_; }
        const std::string& username() const { return username_; }
    };


    template <typename T> void benchmark(sqlite3* db, T& users) {
        std::chrono::system_clock::time_point start{ std::chrono::system_clock::now() };
        std::cout << "Start:          " << start << '\n';

        for (std::size_t i{ 1 }; i != static_cast<std::size_t>(DB_SIZE); ++i) {
            users.emplace_back(db, static_cast<int>(i));
        }
        std::chrono::system_clock::time_point end{ std::chrono::system_clock::now() };

        std::cout << "Vector created: " << end << '\n';
        std::cout << "Duration:       " << (end - start) << '\n';
    }
}
int main_lazy() {
    while (true) {
        std::cout << "Enter option ([f]ill|[i]mmidiate|[l]azy|[e]xit): ";
        std::string option;
        std::cin >> option;

        sqlite3* db = nullptr;
        int rc = sqlite3_open("test.db", &db);
        if (rc != SQLITE_OK) {
            std::cerr << "Cannot open DB: " << sqlite3_errmsg(db) << std::endl;
            return 1;
        }
        if (option.front() == 'f') {
            fill_db(db);
            std::cout << "Filled!\n";
        }
        else if (option.front() == 'i') {
            std::vector<User> users;
            benchmark(db, users);
            std::cout << "Last user's name: " << users.back().name() << '\n';
        }
        else if (option.front() == 'l') {
            LazyVector<User> users;
            benchmark(db, users);
            std::cout << "Last user's name: " << users.back().name() << '\n';
        }
        else if (option.front() == 'e') {
            sqlite3_close(db);
            return 0;
        }
        else {
            std::cout << "Cannot recognize the option\n";
        }
        sqlite3_close(db);
    }
    return 0;
}
