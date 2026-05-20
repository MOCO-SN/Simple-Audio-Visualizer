#include <iostream>
#include <string>
#include <windows.h>
#include <wininet.h>
#include <fstream>
#include <shellapi.h>
#pragma comment(lib, "wininet.lib")

using namespace std;

// Color constants
enum ConsoleColor {
    BLACK = 0,
    DARK_BLUE = 1,
    DARK_GREEN = 2,
    DARK_CYAN = 3,
    DARK_RED = 4,
    DARK_MAGENTA = 5,
    DARK_YELLOW = 6,
    LIGHT_GRAY = 7,
    DARK_GRAY = 8,
    BLUE = 9,
    GREEN = 10,
    CYAN = 11,
    RED = 12,
    MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

void SetColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void SetColorWithBackground(int foreground, int background) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, foreground | (background << 4));
}

void PrintColored(const string& text, int color) {
    SetColor(color);
    cout << text;
    SetColor(LIGHT_GRAY); // Reset to default
}

void PrintLineColored(const string& text, int color) {
    SetColor(color);
    cout << text << endl;
    SetColor(LIGHT_GRAY);
}

string SaveKey;
string key;

string GetHWID()
{
    DWORD serial = 0;
    GetVolumeInformationA("C:\\", NULL, 0, &serial, NULL, NULL, NULL, 0);
    
    char computerName[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD size = sizeof(computerName);
    GetComputerNameA(computerName, &size);
    
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    
    return to_string(serial) + "-" + computerName + "-" + to_string(si.dwProcessorType);
}

string HttpPostJSON(const string& host, const string& path, const string& jsonData)
{
    HINTERNET hNet = InternetOpenA("SMARTCHEAT/1.0", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    if (!hNet) return "{\"success\":false,\"message\":\"InternetOpen failed\"}";

    HINTERNET hConn = InternetConnectA(hNet, host.c_str(),
        INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    if (!hConn) { 
        InternetCloseHandle(hNet); 
        return "{\"success\":false,\"message\":\"Connect failed\"}";
    }

    const char* accept[] = { "application/json", NULL };
    HINTERNET hReq = HttpOpenRequestA(hConn, "POST", path.c_str(),
        "HTTP/1.1", NULL, accept, INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD, 0);
    if (!hReq) {
        InternetCloseHandle(hConn); 
        InternetCloseHandle(hNet);
        return "{\"success\":false,\"message\":\"OpenRequest failed\"}";
    }

    string hdrs = "Content-Type: application/json\r\n";
    hdrs += "Accept: application/json\r\n";
    hdrs += "Content-Length: " + to_string(jsonData.size()) + "\r\n\r\n";

    BOOL sent = HttpSendRequestA(hReq, hdrs.c_str(), (DWORD)hdrs.size(),
        (LPVOID)jsonData.c_str(), (DWORD)jsonData.size());
    
    if (!sent) {
        InternetCloseHandle(hReq); 
        InternetCloseHandle(hConn); 
        InternetCloseHandle(hNet);
        return "{\"success\":false,\"message\":\"SendRequest failed\"}";
    }

    string resp;
    char buf[4096];
    DWORD read = 0;
    while (InternetReadFile(hReq, buf, sizeof(buf) - 1, &read) && read > 0) {
        buf[read] = '\0';
        resp.append(buf, read);
    }

    InternetCloseHandle(hReq); 
    InternetCloseHandle(hConn); 
    InternetCloseHandle(hNet);
    
    return resp.empty() ? "{\"success\":false,\"message\":\"Empty response\"}" : resp;
}

bool fileExists(const string& filename) {
    ifstream file(filename);
    return file.good();
}

void loadSavedKey()
{
    ifstream file("SavedKeys.txt");
    if (file.is_open())
    {
        getline(file, SaveKey);
        file.close();
    }
}

void DisplayMenu(string displayText, int color = CYAN)
{
    PrintLineColored("========================================", color);
    PrintLineColored(displayText, color);
    PrintLineColored("========================================", color);
    cout << endl;
}

void PrintHeader() {
    SetColor(YELLOW);
    cout << "============================================" << endl;
    cout << "|            AUTHENTICATION SYSTEM         |" << endl;
    cout << "============================================" << endl;
    SetColor(LIGHT_GRAY);
    cout << endl;
}

void PrintSuccess(const string& message) {
    SetColor(GREEN);
    cout << "[s] " << message << endl;
    SetColor(LIGHT_GRAY);
}

void PrintError(const string& message) {
    SetColor(RED);
    cout << "[e] " << message << endl;
    SetColor(LIGHT_GRAY);
}

void PrintInfo(const string& message) {
    SetColor(CYAN);
    cout << "[i] " << message << endl;
    SetColor(LIGHT_GRAY);
}

void PrintWarning(const string& message) {
    SetColor(YELLOW);
    cout << "[!] " << message << endl;
    SetColor(LIGHT_GRAY);
}

void LuanchCheat()
{
    // Placeholder for cheat launching logic
    PrintInfo("Launching Controls...");
    ShellExecute(0, 0, "shader\\index.html", 0, 0, SW_SHOW);
 
}

string getKeyUrl(){
    return "https://smarttcheat.interiorsita.com";
}

void openKeyUrl(string url){
    ShellExecute(0, 0, url.c_str(), 0, 0, SW_SHOW);
}

int main()
{       
    loadSavedKey();

    PrintHeader();
    DisplayMenu(getKeyUrl()); 
    openKeyUrl(getKeyUrl());  

    // Check if saved key exists and is valid
    if (fileExists("SavedKeys.txt") && !SaveKey.empty()){
        DisplayMenu("Saved key found! Loading...", GREEN);
        PrintInfo("Loaded saved license key");
        PrintColored("Key: ", LIGHT_GRAY);
        PrintLineColored(SaveKey, YELLOW);
        key = SaveKey;
    }
    else{
        DisplayMenu("First time setup", CYAN);
        PrintWarning("No saved key found");
        PrintColored("Enter license key: ", LIGHT_GRAY);
        getline(cin, key);
        
        if (key.empty()) {
            PrintError("License key cannot be empty!");
            system("pause");
            return 1;
        }
        
        PrintSuccess("Saving key for future use...");
        ofstream file("SavedKeys.txt");
        if (file.is_open()) {
            file << key;
            file.close();
            PrintSuccess("Key saved successfully!");
        }
    }
    
    cout << endl;
    DisplayMenu("SYSTEM INFORMATION", DARK_CYAN);
    
    PrintColored("HWID: ", CYAN);
    string hwid = GetHWID();
    PrintLineColored(hwid, YELLOW);
    
    PrintInfo("Authenticating with server...");
    cout << endl;
    
    string jsonData = "{\"key\":\"" + key + "\",\"hwid\":\"" + GetHWID() + "\"}";
    PrintColored("Request: ", DARK_GRAY);
    PrintLineColored(jsonData, DARK_GRAY);
    
    string response = HttpPostJSON("smarttcheat.interiorsita.com", "/api/client/auth", jsonData);
    
    cout << endl;
    PrintColored("Response: ", CYAN);
    PrintLineColored(response, LIGHT_GRAY);
    
    // Simple check for success
    bool success = response.find("\"success\":true") != string::npos;
    
    cout << endl;
    if (success) {
        DisplayMenu("AUTHENTICATION SUCCESSFUL", GREEN);
        PrintSuccess("Welcome! Access granted.");
        


        // Try to extract message from response if available
        size_t msgPos = response.find("\"message\":\"");
        if (msgPos != string::npos) {
            msgPos += 11;
            size_t msgEnd = response.find("\"", msgPos);
            if (msgEnd != string::npos) {
                string message = response.substr(msgPos, msgEnd - msgPos);
                PrintInfo("Server message: " + message);
            }
        }
        LuanchCheat();
    } else {
        DisplayMenu("AUTHENTICATION FAILED", RED);
        PrintError("Access denied!");
        
        // Try to extract error message from response
        size_t msgPos = response.find("\"message\":\"");
        if (msgPos != string::npos) {
            msgPos += 11;
            size_t msgEnd = response.find("\"", msgPos);
            if (msgEnd != string::npos) {
                string message = response.substr(msgPos, msgEnd - msgPos);
                PrintError("Reason: " + message);
            }
        }
    }
    
    cout << endl;
    SetColor(DARK_GRAY);
    system("pause");
    SetColor(LIGHT_GRAY);
    
    return success ? 0 : 1;
}