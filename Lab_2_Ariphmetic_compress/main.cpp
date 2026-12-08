#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#define size_of_Tab 256
#define size 256
using namespace std;

size_t* create_Tab(unsigned int Tab_size = size_of_Tab);
void delete_Tab(size_t*& Tab);
int fill_frequencies_Tab_from_file(const char* filepath, size_t*& Tab, unsigned int Tab_size = size_of_Tab);
streampos write_Tab_to_file(ofstream& file, size_t* Tab, unsigned int Tab_size = size_of_Tab);
streampos read_Tab_from_file(ifstream& file, size_t* Tab, unsigned int Tab_size = size_of_Tab);


int encode(const char* filepath, const char* filepath_new);
int decode(const char* filepath, const char* filepath_new);

int main() {
    int flag = 0;
    char mode = 0;
    char source[size] = { 0 };
    char destination[size] = { 0 };
    while (mode != 'e' && mode != 'd') {
        cout << "Change if you want to encode(e) or decode(d) your file. Input 'e' or 'd': " << endl;
        cin >> mode;
    }
    cin.ignore();
    cout << "Input source's filepath: " << endl;
    cin.getline(source, size);
    cout << "Input destination's filepath: " << endl;
    cin.getline(destination, size);
    if (mode == 'e') {
        flag = encode(source, destination);
    }
    else {
        flag = decode(source, destination);
    }
    return 1;
}

size_t* create_Tab(unsigned int Tab_size) {
    if (!Tab_size) {
        return nullptr;
    }
    size_t* Tab = new size_t[Tab_size];
    return Tab;
}
void delete_Tab(size_t*& Tab) {
    delete[] Tab;
    Tab = nullptr;
}
int fill_frequencies_Tab_from_file(const char* filepath, size_t*& Tab, unsigned int Tab_size) {
    if (!filepath) {
        return 0;
    }
    ifstream file(filepath);
    if (!file.is_open()) {
        return -1;
    }
    if (file.fail()) {
        file.close();
        return -1;
    }
    if (!Tab) {
        Tab = create_Tab();
        if (!Tab) {
            return 0;
        }
    }
    char temp_symbol = 0;
    try {
        while (file.get(temp_symbol)) {
            Tab[(unsigned char)temp_symbol]++;
        }
        if (file.fail()) {
            throw;
        }
    }
    catch (...) {
        delete_Tab(Tab);
        file.close();
        return -2;
    }
    file.close();
    return 1;
}

streampos write_Tab_to_file(ofstream& file, size_t* Tab, unsigned int Tab_size) {
    if (!Tab || !file.is_open() || file.fail() || !Tab_size) {
        return -3;
    }
    streampos position_for_real_Tab_length = file.tellp();
    if (position_for_real_Tab_length < 0) {
        return -1;
    }
    streampos Tab_begin_position = file.tellp();
    if (Tab_begin_position < 0) {
        return -1;
    }
    unsigned char real_Tab_length = 0;
    if (!file << real_Tab_length) {
        return -2;
    }
    for (int i = 0; i < Tab_size; i++) {
        if (Tab[i]) {
            if (!(file << (unsigned char)i << Tab[i])) {
                return -2;
            }
            real_Tab_length++;
        }
    }
    file.seekp(position_for_real_Tab_length);
    if (!file << real_Tab_length - 1) {
        return -2;
    }
    return Tab_begin_position;
}
streampos read_Tab_from_file(ifstream& file, size_t* Tab, unsigned int Tab_size) {
    if (!Tab || !file.is_open() || file.fail() || !Tab_size) {
        return -3;
    }
    unsigned char real_Tab_length = 0;
    if (!(file >> real_Tab_length)) {
        return -2;
    }
    real_Tab_length++;
    unsigned char j = 0;
    for (int i = 0; i < real_Tab_length; i++) {
        if (!(file >> j >> Tab[j])) {
            return -2;
        }
    }
    return file.tellg();
}

int encode(const char* filepath, const char* filepath_new) {
    return 1;
}

int decode(const char* filepath, const char* filepath_new) {
    return 1;
}