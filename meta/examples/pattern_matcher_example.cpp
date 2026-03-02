#include <chrono>
#include <cstddef>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "../sqlite/sqlite3.h"

import meta;

namespace {
    constexpr std::size_t DB_SIZE{ static_cast<std::size_t>(10) };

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


    void print_select_request(sqlite3* db, sqlite3_stmt* stmt) {
        int colCount = sqlite3_column_count(stmt);
        std::vector<std::string> colNames(colCount);
        for (int i = 0; i < colCount; ++i) {
            colNames[i] = sqlite3_column_name(stmt, i);
            std::cout << colNames[i] << (i < colCount - 1 ? " | " : "\n");
        }

        while (true) {
            int rc = sqlite3_step(stmt);
            if (rc == SQLITE_ROW) {
                for (int i = 0; i < colCount; ++i) {
                    int type = sqlite3_column_type(stmt, i);
                    switch (type) {
                    case SQLITE_INTEGER:
                        std::cout << sqlite3_column_int64(stmt, i);
                        break;
                    case SQLITE_FLOAT:
                        std::cout << sqlite3_column_double(stmt, i);
                        break;
                    case SQLITE_TEXT:
                        std::cout << sqlite3_column_text(stmt, i);
                        break;
                    case SQLITE_BLOB:
                        std::cout << "[BLOB]";
                        break;
                    case SQLITE_NULL:
                    default:
                        std::cout << "NULL";
                    }
                    std::cout << (i < colCount - 1 ? " | " : "");
                }
                std::cout << "\n";
            }
            else if (rc == SQLITE_DONE) {
                // No more rows
                break;
            }
            else {
                std::cerr << "Error during step: " << sqlite3_errmsg(db) << "\n";
                break;
            }
        }

        // 5. Cleanup
        sqlite3_finalize(stmt);
    }
}
int main_pattern_matcher() {
  std::cout << "Enter option ([f]ill|[g]et): ";
  std::string option;
  std::cin >> option;

  sqlite3 *db = nullptr;
  int rc = sqlite3_open("pattern_matcher.db", &db);
  if (rc != SQLITE_OK) {
    std::cerr << "Cannot open DB: " << sqlite3_errmsg(db) << std::endl;
    return 1;
  }
  if (option.front() == 'f') {
    fill_db(db);
    std::cout << "Filled!\n";
  } else if (option.front() == 'g') {
    std::cout << "You can use:\n\tusers\n\tusers[3]\n\tusers[name = User3]!\n\texit\n";

    PatternMatcher<std::string> string_matcher;
    string_matcher.push_back_pattern("users", [db](const std::string &) {
      sqlite3_stmt *stmt;
      if (sqlite3_prepare_v2(db, "SELECT * FROM users", -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << "\n";
        throw std::runtime_error{"Cannot prepare sql statement!"};
      }
      print_select_request(db, stmt);
    });
    string_matcher.push_back_pattern(
        "users\\[(\\d+)\\]",
        [db](const std::string &request) {
          std::regex r{"users\\[(\\d+)\\]"};
          std::smatch matches;
          if (!std::regex_match(request, matches, r)) {
            throw std::logic_error{"Regex MUST match"};
          }
          int user_id{std::stoi(matches[1].str())};
          sqlite3_stmt *stmt;
          if (sqlite3_prepare_v2(db, "SELECT * FROM users WHERE id = ?", -1, &stmt, nullptr) != SQLITE_OK) {
            std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << "\n";
            throw std::runtime_error{"Cannot prepare sql statement!"};
          }
          if (sqlite3_bind_int(stmt, 1, user_id) != SQLITE_OK) {
            throw std::runtime_error{"Cannot bind ID to the parameter of statement"};
          }

          print_select_request(db, stmt);
        },
        true);

    string_matcher.push_back_pattern(
        "users\\[(name|email|username) = (.+)\\]",
        [db](const std::string &request) {
          std::regex r{"users\\[(name|email|username) = (.+)\\]"};
          std::smatch matches;
          if (!std::regex_match(request, matches, r)) {
            throw std::logic_error{"Regex MUST match"};
          }
          sqlite3_stmt *stmt;
          std::ostringstream sql_os;
          sql_os << "SELECT * FROM users WHERE " << matches[1].str() << " = ?";
          if (sqlite3_prepare_v2(db, sql_os.str().c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << "\n";
            throw std::runtime_error{"Cannot prepare sql statement!"};
          }
          if (sqlite3_bind_text(stmt, 1, matches[2].str().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
            throw std::runtime_error{"Cannot bind ID to the parameter of statement"};
          }

          print_select_request(db, stmt);
        },
        true);

    std::cin.ignore();
    while (true) {
      std::cout << ">>> ";
      std::string request;
      std::getline(std::cin, request);
      if (request == "exit") {
          break;
      }
      string_matcher(request);
    }

  } else {
    std::cout << "Cannot recognize the option\n";
  }
  sqlite3_close(db);
  return 0;
}
