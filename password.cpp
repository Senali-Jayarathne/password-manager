#include "password.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <openssl/sha.h>

// Converts raw bytes to a readable hex string
std::string hashPassword(const std::string& password) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(password.c_str()),
           password.length(),
           hash);

    std::stringstream ss;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

void displayEntries(const std::vector<PasswordEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No entries yet.\n";
        return;
    }

    std::cout << "\n--- Saved Sites ---\n";
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(20) << "Site"
              << std::setw(25) << "Username"
              << "Password (hashed)\n";
    std::cout << std::string(80, '-') << "\n";

    for (const PasswordEntry& e : entries) {
        std::cout << std::left
                  << std::setw(5)  << e.id
                  << std::setw(20) << e.site
                  << std::setw(25) << e.username
                  << e.hashedPassword.substr(0, 20) << "..."
                  << "\n";
    }
    std::cout << std::string(80, '-') << "\n\n";
}

void addEntry(std::vector<PasswordEntry>& entries) {
    PasswordEntry e;
    e.id = entries.empty() ? 1 : entries.back().id + 1;

    std::cout << "Site (e.g. google.com): ";
    std::cin.ignore();
    std::getline(std::cin, e.site);

    if (e.site.empty()) {
        std::cout << "Site cannot be empty.\n";
        return;
    }

    std::cout << "Username: ";
    std::getline(std::cin, e.username);

    std::string rawPassword;
    std::cout << "Password: ";
    std::getline(std::cin, rawPassword);

    if (rawPassword.empty()) {
        std::cout << "Password cannot be empty.\n";
        return;
    }

    e.hashedPassword = hashPassword(rawPassword);

    entries.push_back(e);
    std::cout << "Entry saved! Password stored as hash.\n";
}

void searchEntry(const std::vector<PasswordEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No entries yet.\n";
        return;
    }

    std::string site;
    std::cout << "Enter site to search: ";
    std::cin.ignore();
    std::getline(std::cin, site);

    for (const PasswordEntry& e : entries) {
        if (e.site == site) {
            std::cout << "\nFound!\n";
            std::cout << "Site:     " << e.site << "\n";
            std::cout << "Username: " << e.username << "\n";
            std::cout << "Password: [hashed — cannot be reversed]\n\n";
            return;
        }
    }

    std::cout << "No entry found for: " << site << "\n";
}

void deleteEntry(std::vector<PasswordEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No entries to delete.\n";
        return;
    }

    displayEntries(entries);

    int id;
    std::cout << "Enter ID to delete: ";
    std::cin >> id;

    for (int i = 0; i < (int)entries.size(); i++) {
        if (entries[i].id == id) {
            entries.erase(entries.begin() + i);
            std::cout << "Entry [" << id << "] deleted.\n";
            return;
        }
    }

    std::cout << "ID " << id << " not found.\n";
}

void saveEntries(const std::vector<PasswordEntry>& entries) {
    std::ofstream file("passwords.txt");

    if (!file.is_open()) {
        std::cout << "Error: could not save.\n";
        return;
    }

    for (const PasswordEntry& e : entries) {
        file << e.id             << "|"
             << e.site           << "|"
             << e.username       << "|"
             << e.hashedPassword << "\n";
    }

    file.close();
}

void loadEntries(std::vector<PasswordEntry>& entries) {
    std::ifstream file("passwords.txt");
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        PasswordEntry e;

        std::getline(ss, token, '|'); e.id             = std::stoi(token);
        std::getline(ss, token, '|'); e.site           = token;
        std::getline(ss, token, '|'); e.username       = token;
        std::getline(ss, token, '|'); e.hashedPassword = token;

        entries.push_back(e);
    }

    file.close();
}