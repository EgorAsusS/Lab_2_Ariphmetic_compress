#include <iostream>
#include <fstream>
#include <string>
#define size_of_Tab 256
//#define bits_quantity 16
//#define first_quarter 16384
//#define half 32768
//#define third_quarter 49152
//#define full 65535
#define bits_quantity 32
#define first_quarter 1'073'741'824
#define half 2'147'483'648
#define third_quarter 3'221'225'472
#define full 4'294'967'295
using namespace std;

template <class stream_type> int close_file(stream_type& file);
template <class stream_type> int open_file(const char* filepath, stream_type& file, ios_base::openmode mode);

streampos get_file_size(ifstream& file);
streampos get_file_size(const char* filepath);

size_t* create_Tab(unsigned int Tab_size = size_of_Tab);
void delete_Tab(size_t*& Tab);
unsigned int get_non_empty_Tab_elements_number(size_t*& Tab, unsigned int Tab_size = size_of_Tab);

int fill_frequencies_Tab_from_file(ifstream& file, size_t*& Tab, unsigned int& Tab_size);
streampos write_Tab_to_file(ofstream& file, size_t* Tab, unsigned int Tab_size = size_of_Tab);
streampos read_Tab_from_file(ifstream& file, size_t*& Tab, unsigned int Tab_size = size_of_Tab);

size_t fill_interval_Tab_from_frequencies_Tab(size_t* frequencies_Tab, unsigned int frequencies_Tab_size, size_t*& interval_Tab, unsigned int& interval_Tab_size);
int get_realative_index_for_symbol(size_t* frequencies_Tab, unsigned int frequencies_Tab_size, unsigned char symbol);
int get_realative_symbol_for_index(size_t* frequencies_Tab, unsigned int frequencies_Tab_size, unsigned int index);

void write_bit_to_byte(bool bit, unsigned char& byte, unsigned char& current_position_into_byte);
char read_bit_from_byte(unsigned char& byte, unsigned char& current_position_into_byte);
char write_bits_plus_follow_to_file(ofstream& file, bool bit, size_t& bits_to_follow, unsigned char& byte, unsigned char& current_position_into_byte);
char read_bit_from_file(ifstream& file, unsigned char& current_position_into_byte, unsigned char tail_length);

int encode(const char* filepath, const char* filepath_new);
int decode(const char* filepath, const char* filepath_new);

int main() {
    clock_t start = clock();
    clock_t finish = clock();
    streampos source_file_size = 0;
    streampos destination_file_size = 0;

    // auto-tests
    //string filenames[] = {
    //    "254_symbols.txt",
    //    "255_symbols.txt",
    //    "256_symbols.txt",
    //    "empty_file.txt",
    //    "english_text.txt",
    //    "russian_text.txt",
    //    "similar_symbols.txt",
    //    "tail_0.txt",
    //    "tail_1.txt",
    //    "tail_7.txt",
    //    "two_symbols.txt",
    //    "three_symbols.txt",
    //};
    //for (int i = 0; i < sizeof(filenames)/sizeof(string); i++) {
    //    string _source = "source_" + filenames[i];
    //    string _encode = "encode_" + filenames[i];
    //    string _decode = "decode_" + filenames[i];
    //    const char* _s = _source.c_str();
    //    const char* _e = _encode.c_str();
    //    const char* _d = _decode.c_str();
    //    start = clock();
    //    if (encode(_s, _e) <= 0) {
    //        return 1;
    //    }
    //    finish = clock();
    //    cout << i + 1 << endl;
    //    source_file_size = get_file_size(_s);
    //    destination_file_size = get_file_size(_e);
    //    if (source_file_size < 0 || destination_file_size < 0) {
    //        return 3;
    //    }
    //    cout << "spent time: " << (double)((finish - start) / 1000.0) << endl;
    //    cout << "source file size: " << source_file_size << " bytes" << endl;
    //    cout << "encoded file size: " << destination_file_size << " bytes" << endl;
    //    if (source_file_size) {
    //        cout << "compression ratio: " << (double)source_file_size / (double)destination_file_size << endl;
    //    }
    //    else {
    //        cout << "compression ratio: none" << endl;
    //    }
    //    cout << endl;
    //    start = clock();
    //    if (decode(_e, _d) <= 0) {
    //        return 2;
    //    }
    //    finish = clock();
    //    source_file_size = get_file_size(_e);
    //    destination_file_size = get_file_size(_d);
    //    if (source_file_size < 0 || destination_file_size < 0) {
    //        return 3;
    //    }
    //    cout << "spent time: " << (double)((finish - start) / 1000.0) << endl;
    //    cout << "source file size: " << source_file_size << " bytes" << endl;
    //    cout << "decoded file size: " << destination_file_size << " bytes" << endl;
    //    cout << endl;
    //}

    // main mode
    int flag = 0;
    char mode = 0;
    string source;
    string destination;
    while (mode != 'e' && mode != 'd') {
        cout << "Change if you want to encode(e) or decode(d) your file. Input 'e' or 'd': " << endl;
        cin >> mode;
    }
    cin.ignore();
    cout << "Input source's filepath: " << endl;
    getline(cin, source);
    cout << "Input destination's filepath: " << endl;
    getline(cin, destination);
    const char* _s = source.c_str();
    const char* _d = destination.c_str();
    if (mode == 'e') {
        start = clock();
        flag = encode(_s, _d);
        finish = clock();
        source_file_size = get_file_size(_s);
        destination_file_size = get_file_size(_d);
        if (source_file_size < 0 || destination_file_size < 0) {
            cerr << "Error occured while getting file size" << endl;
            return 5;
        }
    }
    else {
        start = clock();
        flag = decode(_s, _d);
        finish = clock();
    }
    if (flag == 1) {
        cout << "successful" << endl;
        cout << "spent time: " << (double)((finish - start) / 1000.0) << endl;
        if (mode == 'e') {
            cout << "source file size: " << source_file_size << " bytes" << endl;
            cout << "encoded file size: " << destination_file_size << " bytes" << endl;
            if (source_file_size) {
                cout << "compression ratio: " << (double)source_file_size / (double)destination_file_size << endl;
            }
            else {
                cout << "compression ratio: none" << endl;
            }
        }
        return 0;
    }
    else if (flag == -1) {
        cerr << "Error occured while openning file" << endl;
        return 1;
    }
    else if (flag == -2) {
        cerr << "Error occured while closing file" << endl;
        return 2;
    }
    else if (flag == -3) {
        cerr << "Error occured while removing file" << endl;
        return 3;
    }
    else {
        cerr << "Error of reading, writing, moving onto file or other error";
        return 4;
    }
}
#define ERROR_OPEN_FILE -1
#define ERROR_CLOSE_FILE -2
#define ERROR_REMOVE_FILE -3
#define ERROR_POSITION_INTO_FILE -4
#define ERROR_WRITE_TO_FILE -2
#define ERROR_READ_FROM_FILE -2

template <class stream_type> int close_file(stream_type& file) {
    try {
        file.close();
    }
    catch (...) {
        return ERROR_CLOSE_FILE;
    }
    return 1;
}
template <class stream_type> int open_file(const char* filepath, stream_type& file, ios_base::openmode mode) {
    if (!filepath) {
        return 0;
    }
    file.open(filepath, mode);
    if (!file.is_open()) {
        return ERROR_OPEN_FILE;
    }
    if (file.fail()) {
        if (close_file(file) < 0) {
            return ERROR_CLOSE_FILE;
        }
        return ERROR_OPEN_FILE;
    }
    return 1;
}

streampos get_file_size(ifstream& file) {
    if (!file.is_open() || file.fail()) {
        return -1;
    }
    streampos position_into_file = file.tellg();
    if (position_into_file < 0) {
        return ERROR_POSITION_INTO_FILE;
    }
    file.seekg(0, std::ios::end);
    streampos file_size = file.tellg();
    file.seekg(position_into_file);
    return file_size;
}
streampos get_file_size(const char* filepath) {
    if (!filepath) {
        return -2;
    }
    ifstream file;
    if (open_file(filepath, file, ios::binary) < 0) {
        return ERROR_OPEN_FILE;
    }
    streampos file_size = get_file_size(file);
    return file_size;
}

size_t* create_Tab(unsigned int Tab_size) {
    if (!Tab_size) {
        return nullptr;
    }
    size_t* Tab = new size_t[Tab_size];
    if (Tab) {
        for (int i = 0; i < Tab_size; i++) {
            Tab[i] = 0;
        }
    }
    return Tab;
}
void delete_Tab(size_t*& Tab) {
    delete[] Tab;
    Tab = nullptr;
}
unsigned int get_non_empty_Tab_elements_number(size_t*& Tab, unsigned int Tab_size) {
    if (!Tab) {
        return 0;
    }
    unsigned int number_of_non_emty_elements = 0;
    for (int i = 0; i < Tab_size; i++) {
        if (Tab[i]) {
            number_of_non_emty_elements++;
        }
    }
    return number_of_non_emty_elements;
}

int fill_frequencies_Tab_from_file(ifstream& file, size_t*& Tab, unsigned int& Tab_size) {
    if (!file.is_open() || file.fail()) {
        return -1;
    }
    if (!Tab) {
        Tab = create_Tab();
        if (!Tab) {
            return 0;
        }
    }
    streampos file_begin = file.tellg();
    if (file_begin < 0) {
        return ERROR_POSITION_INTO_FILE;
    }
    char temp_symbol = 0;
    try {
        while (file.get(temp_symbol)) {
            Tab[(unsigned char)temp_symbol]++;
        }
        if (file.bad() && !file.eof() && file.fail()) {
            throw 0;
        }
    }
    catch (...) {
        delete_Tab(Tab);
        return 0;
    }
    file.clear();
    file.seekg(file_begin);
    return 1;
}

streampos write_Tab_to_file(ofstream& file, size_t* Tab, unsigned int Tab_size) {
    if (!Tab || !file.is_open() || file.fail() || !Tab_size) {
        return -3;
    }
    unsigned int real_Tab_length = get_non_empty_Tab_elements_number(Tab, 256);
    real_Tab_length--;
    if (!file.put((unsigned char)real_Tab_length)) {
        return ERROR_WRITE_TO_FILE;
    }
    for (int i = 0; i < Tab_size; i++) {
        if (Tab[i]) {
            if (!(file.put((unsigned char)i)) || !file.write(reinterpret_cast<const char*>(&(Tab[i])), sizeof(Tab[i]))) {
                return ERROR_WRITE_TO_FILE;
            }
        }
    }
    return file.tellp();
}
streampos read_Tab_from_file(ifstream& file, size_t*& Tab, unsigned int Tab_size) {
    if (!file.is_open() || file.fail() || !Tab_size) {
        return -3;
    }
    if (!Tab) {
        Tab = create_Tab();
        if (!Tab) {
            return -3;
        }
    }
    unsigned int real_Tab_length = 0;
    if (!(file.get(reinterpret_cast<char&>(real_Tab_length)))) {
        return ERROR_READ_FROM_FILE;
    }
    real_Tab_length++;
    unsigned char j = 0;
    for (int i = 0; i < real_Tab_length; i++) {
        if (!(file.get(reinterpret_cast<char&>(j))) || !file.read(reinterpret_cast<char*>(&(Tab[j])), sizeof(Tab[j]))) {
            return ERROR_READ_FROM_FILE;
        }
    }
    return file.tellg();
}

size_t fill_interval_Tab_from_frequencies_Tab(size_t* frequencies_Tab, unsigned int frequencies_Tab_size, size_t*& interval_Tab, unsigned int& interval_Tab_size) {
    if (!frequencies_Tab || !frequencies_Tab_size) {
        return 0;
    }
    if (!interval_Tab) {
        interval_Tab_size = get_non_empty_Tab_elements_number(frequencies_Tab, frequencies_Tab_size) + 1;
        interval_Tab = create_Tab(interval_Tab_size);
        if (!interval_Tab) {
            return 0;
        }
    }
    else if (!interval_Tab_size) {
        return 0;
    }
    int i = 1;
    int j = 0;
    for (i = 1; i < interval_Tab_size; i++) {
        for (; !frequencies_Tab[j]; j++);
        interval_Tab[i] = interval_Tab[i - 1] + frequencies_Tab[j];
        j++;
    }
    return interval_Tab[i - 1];
}
int get_realative_index_for_symbol(size_t* frequencies_Tab, unsigned int frequencies_Tab_size, unsigned char symbol) {
    if (!frequencies_Tab || !frequencies_Tab_size) {
        return -1;
    }
    int j = 0;
    bool is_input_symbol = 1;
    for (int i = 0; i < frequencies_Tab_size && is_input_symbol; i++) {
        if (frequencies_Tab[i]) {
            j++;
        }
        if (i == symbol) {
            is_input_symbol = 0;
            continue;
        }
    }
    return j;
}
int get_realative_symbol_for_index(size_t* frequencies_Tab, unsigned int frequencies_Tab_size, unsigned int index) {
    if (!frequencies_Tab || !frequencies_Tab_size) {
        return -1;
    }
    unsigned char return_value = 0;
    int j = 0;
    if (j == index) {
        return -2;
    }
    for (int i = 0; i < frequencies_Tab_size && j < index; i++) {
        if (frequencies_Tab[i]) {
            j++;
            return_value = i;
        }
    }
    if (j == 0) {
        return -2;
    }
    return return_value;
}

void write_bit_to_byte(bool bit, unsigned char& byte, unsigned char& current_position_into_byte) {
    if (current_position_into_byte >= 8) {
        current_position_into_byte = 0;
    }
    unsigned char mask = 1;
    if (bit) {
        mask = mask << (7 - current_position_into_byte);
        byte = byte | mask;
    }
    current_position_into_byte++;
}
char read_bit_from_byte(unsigned char& byte, unsigned char& current_position_into_byte) {
    if (current_position_into_byte >= 8) {
        current_position_into_byte = 0;
    }
    unsigned char mask = 1;
    mask = mask << (7 - current_position_into_byte);
    current_position_into_byte++;
    return (byte & mask) >> (8 - current_position_into_byte);
}
char write_bits_plus_follow_to_file(ofstream& file, bool bit, size_t& bits_to_follow, unsigned char& byte, unsigned char& current_position_into_byte) {
    if (!file.is_open() || file.fail() || current_position_into_byte > 7) {
        return -3;
    }
    write_bit_to_byte(bit, byte, current_position_into_byte);
    if (current_position_into_byte == 8) {
        if (!(file.put(byte))) {
            return ERROR_WRITE_TO_FILE;
        }
        byte = 0;
        current_position_into_byte = 0;
    }
    for (; bits_to_follow > 0; bits_to_follow--) {
        write_bit_to_byte(!bit, byte, current_position_into_byte);
        if (current_position_into_byte == 8) {
            if (!(file.put(byte))) {
                return ERROR_WRITE_TO_FILE;
            }
            byte = 0;
            current_position_into_byte = 0;
        }
    }
    if (current_position_into_byte != 0) {
        if (!(file.put(byte))) {
            return ERROR_WRITE_TO_FILE;
        }
        file.seekp(-1, std::ios::cur);
        return (8 - current_position_into_byte);
    }
    else {
        return 0;
    }
}
char read_bit_from_file(ifstream& file, unsigned char& current_position_into_byte, unsigned char tail_length) {
    if (!file.is_open() || file.fail() || current_position_into_byte > 7) {
        return -3;
    }
    unsigned char byte = 0;
    char end_of_file = 0;
    if (!(file.get(reinterpret_cast<char&>(byte)))) {
        return ERROR_READ_FROM_FILE;
    }

    if (!(file.get(end_of_file))) {
        if (current_position_into_byte == (7 - tail_length)) {
            return -1;
        }
        else if (current_position_into_byte > (7 - tail_length)) {
            return ERROR_READ_FROM_FILE;
        }
        file.clear();
    }
    else {
        file.seekg(-1, std::ios::cur);
    }
    unsigned char mask = 1;
    if (current_position_into_byte > 7) {
        current_position_into_byte = 0;
    }
    char bit = read_bit_from_byte(byte, current_position_into_byte);
    if (current_position_into_byte == 8) {
        current_position_into_byte = 0;
    }
    else {
        file.seekg(-1, std::ios::cur);
    }
    return bit;
}

#define GENERAL_ERROR 0
int encode(const char* filepath, const char* filepath_new) {
    if (!filepath || !filepath_new) {
        return GENERAL_ERROR;
    }
    size_t* interval_Tab = nullptr;
    size_t* frequencies_Tab = nullptr;
    unsigned int frequencies_Tab_size = size_of_Tab;
    unsigned int interval_Tab_size = 0;
    streampos file_new_position_for_tail = 0;
    streampos file_size = 0;
    unsigned char current_position_into_byte = 3;
    unsigned char tail_length = 0;
    unsigned char symbol = 0;
    size_t delitel = 0;
    unsigned long long l_previous = 0;
    unsigned long long h_previous = full;
    unsigned long long l_current = 0;
    unsigned long long h_current = 0;
    int j = 0;
    bool flag = 0;
    size_t bits_to_follow = 0;
    unsigned char byte = 0;
    ifstream file;
    ofstream file_new;
    int is_error_with_function_for_file = 0;
    try {
        is_error_with_function_for_file = open_file(filepath, file, ios::binary);
        if (is_error_with_function_for_file < 0) {
            throw is_error_with_function_for_file;
        }

        is_error_with_function_for_file = open_file(filepath_new, file_new, ios::out | ios::binary);
        if (is_error_with_function_for_file < 0) {
            throw is_error_with_function_for_file;
        }

        file_size = get_file_size(file);
        if (file_size < 0) {
            throw GENERAL_ERROR;
        }
        else if (file_size == 0) {
            throw 1;
        }
        if (!file_new.write(reinterpret_cast<const char*>(&file_size), sizeof(file_size))) {
            throw GENERAL_ERROR;
        }

        if (fill_frequencies_Tab_from_file(file, frequencies_Tab, frequencies_Tab_size) <= 0) {
            throw GENERAL_ERROR;
        }
        file_new_position_for_tail = write_Tab_to_file(file_new, frequencies_Tab);
        if (file_new_position_for_tail < 0) {
            throw GENERAL_ERROR;
        }
        delitel = fill_interval_Tab_from_frequencies_Tab(frequencies_Tab, frequencies_Tab_size, interval_Tab, interval_Tab_size);
        if (delitel == 0) {
            throw GENERAL_ERROR;
        }
        if (!file.get(reinterpret_cast<char&>(symbol))) {
            throw GENERAL_ERROR;
        }
        size_t remain_bits = bits_quantity - 1;
        do {
            j = get_realative_index_for_symbol(frequencies_Tab, frequencies_Tab_size, symbol);
            if (j < 0) {
                throw GENERAL_ERROR;
            }

            l_current = l_previous + interval_Tab[j - 1] * (h_previous - l_previous + 1) / delitel;
            h_current = l_previous + interval_Tab[j] * (h_previous - l_previous + 1) / delitel - 1;
            flag = 1;
            while (flag) {
                if (h_current < half) {
                    remain_bits = bits_quantity - bits_to_follow - 2;
                    tail_length = write_bits_plus_follow_to_file(file_new, 0, bits_to_follow, byte, current_position_into_byte);
                    if (tail_length < 0 || tail_length > 8) {
                        throw GENERAL_ERROR;
                    }
                }
                else if (l_current >= half) {
                    remain_bits = bits_quantity - bits_to_follow - 2;
                    tail_length = write_bits_plus_follow_to_file(file_new, 1, bits_to_follow, byte, current_position_into_byte);
                    if (tail_length < 0 || tail_length > 8) {
                        throw GENERAL_ERROR;
                    }
                    l_current -= half;
                    h_current -= half;
                }
                else if ((l_current >= first_quarter) && (h_current < third_quarter)) {
                    remain_bits = bits_quantity - 1;
                    bits_to_follow++;
                    l_current -= first_quarter;
                    h_current -= first_quarter;
                }
                else {
                    flag = 0;
                    continue;
                }
                l_current += l_current;
                h_current += h_current + 1;
            }
            l_previous = l_current;
            h_previous = h_current;
        } while (file.get(reinterpret_cast<char&>(symbol)));
        if (bits_to_follow) {
            bits_to_follow += remain_bits - 1;
        }
        else {
            bits_to_follow = remain_bits;
        }
        if (l_current < half) {
            tail_length = write_bits_plus_follow_to_file(file_new, 0, bits_to_follow, byte, current_position_into_byte);
        }
        else {
            tail_length = write_bits_plus_follow_to_file(file_new, 1, bits_to_follow, byte, current_position_into_byte);
        }
        if (file.bad() && !file.eof() && file.fail()) {
            throw GENERAL_ERROR;
        }
        if (tail_length != 0) {
            if (close_file(file_new) < 0) {
                throw ERROR_CLOSE_FILE;
            }
            ifstream file_new_read;
            is_error_with_function_for_file = open_file(filepath_new, file_new_read, ios::binary);
            if (is_error_with_function_for_file < 0) {
                throw is_error_with_function_for_file;
            }
            file_new_read.seekg(file_new_position_for_tail);
            byte = 0;
            if (!file_new_read.get(reinterpret_cast<char&>(byte))) {
                throw GENERAL_ERROR;
            }

            tail_length = tail_length << 5;
            byte = byte | tail_length;
            if (close_file(file_new_read) < 0) {
                throw ERROR_CLOSE_FILE;
            }
            is_error_with_function_for_file = open_file(filepath_new, file_new, ios::in | ios::out | ios::binary);
            if (is_error_with_function_for_file < 0) {
                throw is_error_with_function_for_file;
            }
            file_new.seekp(file_new_position_for_tail);
            if (!(file_new.put(byte))) {
                throw GENERAL_ERROR;
            }
        }
        if (close_file(file) < 0 || close_file(file_new) < 0) {
            throw ERROR_CLOSE_FILE;
        }
        return 1;
    }
    catch (int return_value) {
        if (file_new.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
            }
        }
        if (file.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
                if (!remove(filepath_new)) {
                    return_value = ERROR_REMOVE_FILE;
                }
            }
        }
        delete_Tab(frequencies_Tab);
        delete_Tab(interval_Tab);
        return return_value;
    }
    catch (...) {
        int return_value = GENERAL_ERROR;
        if (file_new.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
            }
        }
        if (file.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
                if (!remove(filepath_new)) {
                    return_value = ERROR_REMOVE_FILE;
                }
            }
        }
        delete_Tab(frequencies_Tab);
        delete_Tab(interval_Tab);
        return return_value;
    }
}
int decode(const char* filepath, const char* filepath_new) {
    if (!filepath || !filepath_new) {
        return GENERAL_ERROR;
    }
    size_t* interval_Tab = nullptr;
    size_t* frequencies_Tab = nullptr;
    unsigned int frequencies_Tab_size = size_of_Tab;
    unsigned int interval_Tab_size = 0;
    streampos file_new_position_for_tail = 0;
    streampos file_size = 0;
    unsigned char current_position_into_byte = 0;
    unsigned char tail_length = 0;
    unsigned long value = 0;
    char bit = 0;
    int symbol = 0;
    unsigned int j = 0;
    size_t delitel = 0;
    size_t freq = 0;
    unsigned long long l_previous = 0;
    unsigned long long h_previous = full;
    unsigned long long l_current = 0;
    unsigned long long h_current = 0;
    bool flag = 0;
    ifstream file;
    ofstream file_new;
    int is_error_with_function_for_file = 0;
    try {
        is_error_with_function_for_file = open_file(filepath, file, ios::binary);
        if (is_error_with_function_for_file < 0) {
            throw is_error_with_function_for_file;
        }

        is_error_with_function_for_file = open_file(filepath_new, file_new, ios::binary);
        if (is_error_with_function_for_file < 0) {
            throw is_error_with_function_for_file;
        }

        if (!file.read(reinterpret_cast<char*>(&file_size), sizeof(file_size))) {
            if (file.bad() && !file.eof() && file.fail()) {
                throw GENERAL_ERROR;
            }
            throw 1;
        }

        file_new_position_for_tail = read_Tab_from_file(file, frequencies_Tab);
        if (file_new_position_for_tail < 0) {
            throw GENERAL_ERROR;
        }

        delitel = fill_interval_Tab_from_frequencies_Tab(frequencies_Tab, frequencies_Tab_size, interval_Tab, interval_Tab_size);
        if (delitel == 0) {
            throw GENERAL_ERROR;
        }

        for (int i = 0; i < 3; i++) {
            bit = read_bit_from_file(file, current_position_into_byte, tail_length);
            if (bit < 0) {
                throw GENERAL_ERROR;
            }
            tail_length += tail_length + bit;
        }
        for (int i = 0; i < bits_quantity; i++) {
            bit = read_bit_from_file(file, current_position_into_byte, tail_length);
            if (bit < 0) {
                if (i != 31) {
                    throw GENERAL_ERROR;
                }
                continue;
            }
            value += value + bit;
        }

        size_t count = 0;
        do {
            freq = (((unsigned long long)value - l_previous + 1) * delitel - 1) / (h_previous - l_previous + 1);
            for (j = 1; interval_Tab[j] <= freq; j++);
            if (j >= interval_Tab_size) {
                throw GENERAL_ERROR;
            }

            symbol = get_realative_symbol_for_index(frequencies_Tab, frequencies_Tab_size, j);
            if (symbol < 0) {
                throw GENERAL_ERROR;
            }

            if (!file_new.put((unsigned char)symbol)) {
                throw GENERAL_ERROR;
            }
            count++;

            l_current = l_previous + interval_Tab[j - 1] * (h_previous - l_previous + 1) / delitel;
            h_current = l_previous + interval_Tab[j] * (h_previous - l_previous + 1) / delitel - 1;

            flag = 2;
            while (flag) {
                if (h_current >= half) {
                    if (l_current >= half) {
                        l_current -= half;
                        h_current -= half;
                        value -= half;
                    }
                    else if ((l_current >= first_quarter) && (h_current < third_quarter)) {
                        l_current -= first_quarter;
                        h_current -= first_quarter;
                        value -= first_quarter;
                    }
                    else {
                        flag = 0;
                        continue;
                    }
                }
                l_current += l_current;
                h_current += h_current + 1;
                bit = read_bit_from_file(file, current_position_into_byte, tail_length);
                if (bit < 0) {
                    if (bit == -1) {
                        flag = 0;
                        continue;
                    }
                    else {
                        throw GENERAL_ERROR;
                    }
                }
                value += value + bit;
            }
            l_previous = l_current;
            h_previous = h_current;
        } while (file);
        if (count < file_size) {
            freq = (((unsigned long long)value - l_previous + 1) * delitel - 1) / (h_previous - l_previous + 1);
            for (j = 1; interval_Tab[j] <= freq; j++);
            if (j >= interval_Tab_size) {
                throw GENERAL_ERROR;
            }

            symbol = get_realative_symbol_for_index(frequencies_Tab, frequencies_Tab_size, j);
            if (symbol < 0) {
                throw GENERAL_ERROR;
            }
            while (count < file_size) {
                if (!file_new.put((unsigned char)symbol)) {
                    throw GENERAL_ERROR;
                }
                count++;
            }
        }
        if (file.bad() && !file.eof() && file.fail()) {
            throw GENERAL_ERROR;
        }
        if (close_file(file) < 0 || close_file(file_new) < 0) {
            throw ERROR_CLOSE_FILE;
        }
        return 1;
    }
    catch (int return_value) {
        if (file_new.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
            }
        }
        if (file.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
                if (!remove(filepath_new)) {
                    return_value = ERROR_REMOVE_FILE;
                }
            }
        }
        delete_Tab(frequencies_Tab);
        delete_Tab(interval_Tab);
        return return_value;
    }
    catch (...) {
        int return_value = GENERAL_ERROR;
        if (file_new.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
            }
        }
        if (file.is_open()) {
            if (close_file(file_new) < 0) {
                return_value = ERROR_CLOSE_FILE;
                if (!remove(filepath_new)) {
                    return_value = ERROR_REMOVE_FILE;
                }
            }
        }
        delete_Tab(frequencies_Tab);
        delete_Tab(interval_Tab);
        return return_value;
    }
}
#undef GENERAL_ERROR
#undef ERROR_OPEN_FILE
#undef ERROR_CLOSE_FILE
#undef ERROR_REMOVE_FILE
#undef ERROR_POSITION_INTO_FILE
#undef ERROR_WRITE_TO_FILE
#undef ERROR_READ_FROM_FILE