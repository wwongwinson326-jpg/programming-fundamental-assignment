// *********************************************************
// Program: TT7L_G01_main.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: [confirm lecture section]
// Tutorial Class: TT7L [confirm]
// Trimester: 2630
// Member_1: [ID] | [NAME] | [EMAIL] | [PHONE]
// Member_2: [ID] | [NAME] | [EMAIL] | [PHONE]
// Member_3: [ID] | [NAME] | [EMAIL] | [PHONE]
// Member_4: [ID] | [NAME] | [EMAIL] | [PHONE]
// *********************************************************
// Task Distribution
// Member_1: [actual tasks performed]
// Member_2: [actual tasks performed]
// Member_3: [actual tasks performed]
// Member_4: [actual tasks performed]
// *********************************************************

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Store column information
struct Column {
    string name;
    string type;
};

// Store marksheet information
struct Marksheet {
    string name;
    vector<Column> columns;
    vector<vector<string>> rows;
};

// Remove spaces, tabs and line breaks from both ends.
// Parameters: text is any input string.
// Pre: None.
// Returns: The trimmed text, or an empty string if nothing is left.
// Post: text is unchanged.
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

// Read one field. Two quotes inside a quoted field mean one quote.
// Parameters: text is a copy of the input. value stores the result.
// Pre: Use one field at a time.
// Returns: True for a valid field, false otherwise.
// Post: Use value only if the function returns true. "" is valid.
bool decodeField(string text, string& value) {
    text = trim(text);
    if (text.empty()) {
        return false;
    }
    if (text.front() != '"') {
        value = text;
        return text.find('"') == string::npos;
    }
    if (text.size() < 2 || text.back() != '"') {
        return false;
    }
    value.clear();
    for (size_t i = 1; i + 1 < text.size(); i++) {
        if (text[i] == '"') {
            if (i + 2 >= text.size() || text[i + 1] != '"') {
                return false;
            }
            i++;
        }
        value += text[i];
    }
    return true;
}

// Split a list at commas outside quotes.
// Parameters: text contains the list to split.
// Pre: Remove the outer brackets before calling this function.
// Returns: A list of fields. Unmatched quotes give an empty list.
// Post: Commas inside quotes stay in the field. A final comma adds no field.
vector<string> splitCSV(const string& text) {
    vector<string> result;
    string current;
    bool insideQuotes = false;

    for (char ch : text) {
        if (ch == '"') {
            insideQuotes = !insideQuotes;
            current += ch;
        }
        else if (ch == ',' && !insideQuotes) {
            result.push_back(trim(current));
            current.clear();
        }
        else {
            current += ch;
        }
    }

    if (insideQuotes) {
        return {};
    }
    if (!trim(current).empty()) {
        result.push_back(trim(current));
    }

    return result;
}

// Turn one row into CSV text.
// Parameters: values holds the fields in column order.
// Pre: None.
// Returns: One CSV line without a newline.
// Post: Each quote in a field becomes two quotes. The input stays the same.
string joinCSV(const vector<string>& values) {
    string result;

    for (size_t i = 0; i < values.size(); i++) {
        if (i > 0) {
            result += ",";
        }

        const string& field = values[i];
        if (field.find_first_of(",\"\r\n") == string::npos) {
            result += field;
        }
        else {
            result += '"';
            for (char ch : field) {
                if (ch == '"') {
                    result += '"';
                }
                result += ch;
            }
            result += '"';
        }
    }

    return result;
}

// Check whether a command begins with a keyword
// Parameters: text is the command. keyword is the word or phrase to look for.
// Pre: None.
// Returns: True if text starts with keyword.
// Post: Both strings are unchanged.
bool startsWith(const string& text, const string& keyword) {
    return text.find(keyword) == 0;
}

// Show the sheet on screen and write it to a file.
// Parameters: marksheet holds the data. outputFile is the open file.
// Pre: The sheet exists and the program can write to the file.
// Returns: void.
// Post: Only the screen shows column letters and row numbers.
void printMarksheet(
    const Marksheet& marksheet,
    ofstream& outputFile
) {
    // Column letters for screen
    cout << "-";

    for (size_t i = 0; i < marksheet.columns.size(); i++) {
        cout << "," << char('A' + i);
    }

    cout << endl;

    // Column names
    vector<string> headers;

    for (const Column& column : marksheet.columns) {
        headers.push_back(column.name);
    }

    // Screen header with row number
    cout << "0," << joinCSV(headers) << endl;

    // File header without row number
    outputFile << joinCSV(headers) << endl;

    // Student records
    for (size_t i = 0; i < marksheet.rows.size(); i++) {
        string rowText = joinCSV(marksheet.rows[i]);

        // Screen output
        cout << (i + 1) << "," << rowText << endl;

        // File output
        outputFile << rowText << endl;
    }
}

// Create a sheet after checking every column.
// Parameters: command describes the new sheet. marksheet is the current sheet.
// Pre: command starts with CREATE MARKSHEET.
// Returns: void.
// Post: A valid sheet replaces the old one. It has 1 to 10 columns and no rows.
//       If a check fails, show an error and keep the old sheet.
void createMarksheet(
    const string& command,
    Marksheet& marksheet
) {
    size_t nameStart = string("CREATE MARKSHEET ").length();
    size_t bracketPosition = command.find('(', nameStart);

    if (bracketPosition == string::npos) {
        cout << "Invalid CREATE MARKSHEET command." << endl;
        return;
    }

    // Only replace the current sheet after all columns pass validation.
    Marksheet candidate;
    candidate.name = trim(
        command.substr(
            nameStart,
            bracketPosition - nameStart
        )
    );

    size_t openBrace = command.find('{', bracketPosition);
    size_t closeBrace = command.rfind('}');

    if (openBrace == string::npos ||
        closeBrace == string::npos ||
        closeBrace <= openBrace || candidate.name.empty() ||
        !trim(command.substr(bracketPosition + 1, openBrace - bracketPosition - 1)).empty() ||
        trim(command.substr(closeBrace + 1)) != ");") {

        cout << "Invalid marksheet structure." << endl;
        return;
    }

    string columnText = command.substr(
        openBrace + 1,
        closeBrace - openBrace - 1
    );

    vector<string> columnDefinitions = splitCSV(columnText);
    if (columnDefinitions.empty()) {
        cout << "Invalid marksheet structure." << endl;
        return;
    }

    for (const string& definition : columnDefinitions) {
        size_t colonPosition = definition.find(':');

        Column column;
        if (colonPosition == string::npos ||
            !decodeField(definition.substr(0, colonPosition), column.name) ||
            trim(column.name).empty() ||
            !decodeField(definition.substr(colonPosition + 1), column.type)) {
            cout << "Invalid column definition." << endl;
            return;
        }

        if (column.type != "str" &&
            column.type != "int") {
            cout << "Unsupported data type." << endl;
            return;
        }

        if (candidate.columns.size() >= 10) {
            cout << "Maximum 10 columns allowed." << endl;
            return;
        }

        candidate.columns.push_back(column);
    }
    marksheet = candidate;
}

// Add one student at the row given by LOC.
// Parameters: command gives the row and its position. marksheet holds the rows.
// Pre: command starts with INSERT INTO.
// Returns: void.
// Post: Insert the row at LOC. Move later rows down by one.
//       If a check fails, show an error and leave the rows unchanged.
void insertStudent(
    const string& command,
    Marksheet& marksheet
) {
    size_t intoStart = string("INSERT INTO ").length();
    size_t locPosition = command.find(" LOC ");

    if (locPosition == string::npos) {
        cout << "Invalid INSERT command." << endl;
        return;
    }

    string targetName = trim(
        command.substr(
            intoStart,
            locPosition - intoStart
        )
    );

    if (targetName.empty() || targetName != marksheet.name) {
        cout << "Marksheet not found." << endl;
        return;
    }

    size_t setPosition = command.find(" SET ", locPosition);

    if (setPosition == string::npos) {
        cout << "Invalid INSERT command." << endl;
        return;
    }

    string locationText = trim(
        command.substr(
            locPosition + 5,
            setPosition - (locPosition + 5)
        )
    );

    int location;

    try {
        size_t processed = 0;
        // Check how much text stoi used so that 1abc fails.
        location = stoi(locationText, &processed);
        if (processed != locationText.size()) {
            cout << "Invalid row location." << endl;
            return;
        }
    }
    catch (...) {
        cout << "Invalid row location." << endl;
        return;
    }

    size_t openBracket = command.find('[', setPosition);
    size_t closeBracket = command.rfind(']');

    if (openBracket == string::npos ||
        closeBracket == string::npos || closeBracket <= openBracket ||
        trim(command.substr(closeBracket + 1)) != ";") {

        cout << "Invalid student data." << endl;
        return;
    }

    string valuesText = command.substr(
        openBracket + 1,
        closeBracket - openBracket - 1
    );

    vector<string> values = splitCSV(valuesText);
    if (values.empty() || trim(valuesText).back() == ',') {
        cout << "Invalid student data." << endl;
        return;
    }

    for (string& value : values) {
        // The first argument copies the field. The second saves the result.
        if (!decodeField(value, value)) {
            cout << "Invalid student data." << endl;
            return;
        }
    }

    if (values.size() != marksheet.columns.size()) {
        cout << "Column count does not match." << endl;
        return;
    }

    // Validate integer columns
    for (size_t i = 0; i < values.size(); i++) {
        if (marksheet.columns[i].type == "int") {
            try {
                size_t processed = 0;

                stoi(values[i], &processed);

                if (processed != values[i].length()) {
                    cout << "Invalid integer value." << endl;
                    return;
                }
            }
            catch (...) {
                cout << "Invalid integer value." << endl;
                return;
            }
        }
    }

    if (location < 1 ||
        location > static_cast<int>(marksheet.rows.size()) + 1) {

        cout << "Invalid row location." << endl;
        return;
    }

    // LOC starts at 1, but the first vector index is 0.
    marksheet.rows.insert(
        marksheet.rows.begin() + location - 1,
        values
    );
}

// Read each A1 command, run it and close the files at the end.
// Parameters: No parameters. Reads fileInput.ms in the working directory.
// Pre: The program must be able to read the input and write a separate file.
// Returns: 1 if a file fails to open. Otherwise, 0.
// Post: Commands run in order. A bad row does not stop the next command.
int main() {
    const string inputFilename = "fileInput.ms";
    // A1 displays a logical markbook path. Read from the working directory.
    const string markbookName = "C:\\markbooks\\" + inputFilename;
    ifstream inputFile(inputFilename);

    if (!inputFile.is_open()) {
        cout << "Error: Cannot open " << inputFilename << endl;
        return 1;
    }

    Marksheet marksheet;

    string outputFilename = "fileOutput.txt";
    ofstream outputFile;

    string line;
    string command;

    bool readingMarksheet = false;

    while (getline(inputFile, line)) {
        line = trim(line);

        if (line.empty()) {
            continue;
        }

        // Combine multiline CREATE MARKSHEET command
        if (readingMarksheet &&
            (startsWith(line, "CREATE ") || startsWith(line, "INSERT ") ||
             startsWith(line, "PRINT ") || line == "MARKBOOKS;" ||
             line == "MARKSHEETS;")) {
            cout << "Incomplete CREATE MARKSHEET command." << endl;
            readingMarksheet = false;
            command.clear();
        }
        if (readingMarksheet) {
            command += "\n" + line;

            if (line.back() == ';') {
                readingMarksheet = false;

                cout << "> " << command << endl;

                createMarksheet(command, marksheet);

                command.clear();
            }

            continue;
        }

        // CREATE FILE
        if (startsWith(line, "CREATE FILE ")) {
            cout << "> " << line << endl;

            string filename = trim(
                line.substr(string("CREATE FILE ").length())
            );

            if (!filename.empty() && filename.back() == ';') {
                filename.pop_back();
            }

            outputFilename = trim(filename);

            if (outputFile.is_open()) {
                outputFile.close();
            }

            outputFile.open(outputFilename);

            if (!outputFile.is_open()) {
                cout << "Error: Cannot create output file." << endl;
                return 1;
            }
        }

        // MARKBOOKS
        else if (line == "MARKBOOKS;") {
            cout << "> " << line << endl;

            cout << markbookName << endl;
        }

        // CREATE MARKSHEET
        else if (startsWith(line, "CREATE MARKSHEET ")) {
            command = line;

            if (line.back() != ';') {
                readingMarksheet = true;
            }
            else {
                cout << "> " << command << endl;

                createMarksheet(command, marksheet);

                command.clear();
            }
        }

        // MARKSHEETS
        else if (line == "MARKSHEETS;") {
            cout << "> " << line << endl;

            if (!marksheet.name.empty()) {
                cout << marksheet.name << endl;
            }
        }

        // INSERT INTO
        else if (startsWith(line, "INSERT INTO ")) {
            cout << "> " << line << endl;

            insertStudent(line, marksheet);
        }

        // PRINT
        else if (startsWith(line, "PRINT ") || line == "PRINT" || line == "PRINT;") {
            cout << "> " << line << endl;
            if (line.size() <= 6 || line.back() != ';') {
                cout << "Invalid PRINT command." << endl;
                continue;
            }
            string targetName = trim(line.substr(6, line.size() - 7));
            if (targetName.empty() || targetName.find(';') != string::npos) {
                cout << "Invalid PRINT command." << endl;
                continue;
            }
            if (targetName != marksheet.name) {
                cout << "Marksheet not found." << endl;
                continue;
            }
            if (!outputFile.is_open()) {
                outputFile.open(outputFilename);
            }
            if (!outputFile.is_open()) {
                cout << "Error: Cannot create output file." << endl;
                return 1;
            }
            outputFile << "> " << line << endl;
            printMarksheet(marksheet, outputFile);
        }

        else {
            cout << "Unknown command: " << line << endl;
        }
    }

    if (readingMarksheet) {
        cout << "Incomplete CREATE MARKSHEET command." << endl;
    }
    inputFile.close();

    if (outputFile.is_open()) {
        outputFile.close();
    }

    return 0;
}
