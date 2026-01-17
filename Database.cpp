#include "Database.hpp"
#include <iostream>

Database::Database() : conn(nullptr) {}

Database::~Database() {
    disconnect();
}


bool Database::connect(const std::string& host, const std::string& user,
                    const std::string& password, const std::string& db) {
                        conn = mysql_init(nullptr);
                   
if (!conn) {
    std::cerr << "Error";
    return false;

}

if (!mysql_real_connect(conn, host.c_str(), user.c_str(), password.c_str(), db.c_str(), 0, nullptr, 0)) {
    std::cerr << mysql_error(conn);
    return false;

}

std::cout << "Connected!";
return true;
};


void Database::disconnect() {
    if (conn) {
        mysql_close(conn);
        conn = nullptr;
    }
}


bool Database::addUser(const std::string& name, const std::string& key){
    std::string query = "INSERT INTO users (name, temp_key) VALUES ('" + 
                        name + "', '" + key + "')";

    if (mysql_query(conn, query.c_str())) {
        std::cerr << mysql_error(conn);
        return false;
    }

    std::cout << "User added!" << name << std::endl;
    return true;

}