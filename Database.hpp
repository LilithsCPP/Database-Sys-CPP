#ifndef DATABASE_HPP
#define DATABASE_HPP


#include <mysql/mysql.h>
#include <string>

class Database {

private:

    MYSQL* conn;

public:
    Database();
    ~Database();

    bool connect(const std::string& host, const std::string& user,
                    const std::string& password, const std::string& db);
        void disconnect();


    bool addUser(const std::string& name, const std::string& key);
    void printUsers();
    bool findUser(const std::string& key);

};



#endif