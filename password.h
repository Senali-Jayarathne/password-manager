#ifndef PASSWORD_H
#define PASSWORD_H

#include <string>
#include <vector>

struct PasswordEntry {
    int id;
    std::string site;
    std::string username;
    std::string hashedPassword;
};

std::string hashPassword(const std::string& password);
void displayEntries(const std::vector<PasswordEntry>& entries);
void addEntry(std::vector<PasswordEntry>& entries);
void searchEntry(const std::vector<PasswordEntry>& entries);
void deleteEntry(std::vector<PasswordEntry>& entries);
void saveEntries(const std::vector<PasswordEntry>& entries);
void loadEntries(std::vector<PasswordEntry>& entries);

#endif