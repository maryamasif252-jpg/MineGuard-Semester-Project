/*
 * Project:     Mine Guard - Coal Mine Safety and Crew Management System
 * Facility:    Sor Range Colliery, Quetta
 * Course:      Fundamentals of Computer Programming (C++) Lab - BS AI (Fall 2026)
 * Institution: NUST Balochistan Campus, Quetta
 * Author:      Mariam Asif (CMS ID: 601024)
 * Partner:     [Eshita Gelra] (CMS ID: [621019])
 * Compile:     g++ -std=c++11 MineGuard.cpp -o MineGuard
 */

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>
using namespace std;

// File Name Constants
const string USERS_FILE = "users.txt", WORKERS_FILE = "workers.txt", REJECTED_FILE = "rejected.txt", LOG_FILE = "mine_log.txt";
const string GAS_FILE = "gas_log.txt", SECTIONS_FILE = "sections.txt", REQUESTS_FILE = "crew_requests.txt", TUNNELS_FILE = "tunnels.txt";

// Module 01 Constants (R1.1 - R1.8)
const int MAX_USERS = 50, MAX_ATTEMPTS = 4, MAX_RUN_FAILS = 6, UNAME_MIN_LEN = 4, UNAME_MAX_LEN = 10;
const int PASS_MIN_LEN = 10, PASS_MAX_LEN = 16, PASS_MIN_DIGITS = 2, MAX_SAME_RUN = 3, DIGIT_FLIP = 9;
const string PASS_SPECIALS = "!&*?", SHIFT_LETTERS = "ABC", ROLE_LETTERS = "OSG";
const int DATE_LEN = 4, NUM_MONTHS = 12, DAYS_IN_YEAR = 365;
const int MONTH_DAYS[NUM_MONTHS] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Module 02 Constants (R2.1 - R2.7)
const int TAG_LEN = 13, HYPHEN_1 = 3, HYPHEN_2 = 8, HYPHEN_3 = 11, EMP_POS = 4, EMP_LEN = 4, SHIFT_POS = 9, SKILL_POS = 10, CHECK_POS = 12;
const int EMP_MIN = 1000, EMP_MAX = 8999, NUM_SKILLS = 5, FOREMAN = 5, CHECK_MOD = 11, CHECK_TEN = 10;
const string SKILL_NAMES[NUM_SKILLS] = {"Helper", "Loader", "Driller", "Blaster", "Foreman"};
const int TAG_OK = 0, ERR_FORMAT = 1, ERR_MINE = 2, ERR_EMPLOYEE = 3, ERR_SHIFT = 4, ERR_SKILL = 5, ERR_CHECK = 6;
const string TAG_RESULTS[] = {"VALID", "FORMAT", "MINE", "EMPLOYEE", "SHIFT", "SKILL", "CHECK"};

// Module 05 Constants (R5.1 - R5.8)
const int NUM_SECTIONS = 5, NUM_READINGS = 8, HOURS_STEP = 3, SENSOR_FAIL_LIMIT = 3, HIGH_RUN = 2;
const double FAILED_READING = -1.0, CLOSE_LEVEL = 2.5, HIGH_LEVEL = 1.5, RESTRICT_LEVEL = 1.0;
const int GAS_OPEN = 0, GAS_RESTRICTED = 1, GAS_CLOSED = 2, GAS_SENSOR = 3;
const string GAS_NAMES[] = {"OPEN", "RESTRICTED", "CLOSED", "SENSOR-FAIL"};

// Module 06 Constants (R6.1 - R6.5)
const int MED_DUE_DAYS = 180, MED_SOON_FROM = 151, REST_HOURS = 48;
const int FIT_OK = 0, FIT_SOON = 1, FIT_DUE = 2, FIT_REST = 3;
const string FIT_NAMES[] = {"FIT", "MEDICAL-SOON", "MEDICAL-DUE", "REST"};

// Module 07 Constants (R7.1 - R7.5)
const int DEPTH_DIV = 100, DEPTH_WEIGHT = 3, TONNE_DIV = 20, MAX_REQUEST_LINES = 50;

// Module 08 Constants (R8.1 - R8.9)
const int RESTRICTED_CAP = 4;
const int CS_STAFFED = 0, CS_CLOSED = 1, CS_SENSOR = 2, CS_NOESC = 3, CS_LONGESC = 4, CS_NOFOREMAN = 5, CS_CANCELLED = 6;
const string CREW_NAMES[] = {"STAFFED", "CLOSED", "SENSOR-FAIL", "NO-ESCAPE", "LONG-ESCAPE", "NO-FOREMAN", "CANCELLED"};
const int RQ_FULL = 0, RQ_CAPPED = 1, RQ_SHORT = 2, RQ_NONE = 3;
const string RQ_NAMES[] = {"FULL", "CAPPED", "SHORT", "NONE"};
const int W_OTHER = -3, W_BLOCKED = -2, W_STANDBY = -1, W_FREE = 0, PART1_COLS = 4;
const string PART1_NAMES[PART1_COLS] = {"Assigned", "Standby", "Eligible unused", "Blocked"};

// Module 09 Constants (R9.1 - R9.6)
const int NUM_CYL = 3, OXY_BASE = 30, OXY_DEPTH_DIV = 20, NO_ANSWER = 1000000000;
const int CYL_MINUTES[NUM_CYL] = {60, 45, 20};
const string CYL_NAMES[NUM_CYL] = {"Large", "Medium", "Small"};

// Module 10 Constants (R10.1 - R10.6)
const int NUM_JUNCTIONS = 6, EXIT_JUNCTION = 0, JUNCTION_MINUTES = 2;
const double WALK_SPEED = 40.0, ESCAPE_LIMIT = 30.0;
const int ESC_OK = 0, ESC_NONE = 1, ESC_LONG = 2, ESC_SKIP = 3;

// Module 11 Constants (R11.1 - R11.5)
const int SERIAL_DIGITS = 4, LOG_VIEW_LINES = 10, UNDO_MAX = 3, MAX_PENDING = 30;
const int U_TYPE = 0, U_USER = 1, U_TAG = 2, U_NAME = 3, U_HOURS = 4, U_MED = 5, U_POS = 6, UNDO_FIELDS = 7;

// Menu Constants (I.1 - I.4, R1.7)
const int MENU_COUNT = 22;
const string MENU_TEXT[MENU_COUNT] = {
    "Load workers", "Show workers", "Decode a tag", "Search workers", "Add worker",
    "Change hours", "New medical date", "Delete worker", "Undo", "Gas monitor",
    "Fitness check", "Sections and demand", "Escape routes", "Assign crews", "Oxygen plan",
    "Cylinder calculator", "Shift report", "View shift report", "Add user", "Unlock user",
    "List users", "View log"};
const string MENU_ROLES[MENU_COUNT] = {
    "OS", "OS", "OS", "OSG", "OS", "OS", "OS", "OS", "OS", "OS", "OS",
    "OS", "OS", "OS", "OS", "OS", "OS", "OSG", "O", "O", "O", "O"};

// ===================== FUNCTION PROTOTYPES (GROUPED BY MODULE) =====================

// Helper Functions
string trimStr(string s);
string upperStr(string s);
string lowerStr(string s);
bool readLine(string prompt, string &out);
bool toInt(string s, int &value);
bool readInt(string prompt, int &value);
int splitWords(string line, string words[], int maxWords);
void showFile(string name);

// Module 01: User Login and Shift Entry (R1.1 - R1.8)
int loadUsers(string uName[], string uPass[], char uRole[], int uFail[]);
void saveUsers(string uName[], string uPass[], char uRole[], int uFail[], int uCount);
string encodePassword(string plain);
string policyError(string pass, string user);
int findUser(string uName[], int uCount, string name);
int tryLogin(string uName[], string uPass[], char uRole[], int uFail[], int uCount, string name, string pass, int *runFails, string pend[], int *pendCount);
bool loginScreen(string uName[], string uPass[], char uRole[], int uFail[], int uCount, int *runFails, string pend[], int *pendCount, string *who, char *role);
bool validDate(string d);
bool askDate(string *date);
bool askShift(char *shift);
void addUser(string user, string date, string uName[], string uPass[], char uRole[], int uFail[], int *uCount);
void unlockUser(string user, string date, string uName[], string uPass[], char uRole[], int uFail[], int uCount);
void listUsers(string uName[], char uRole[], int uFail[], int uCount);

// Module 02: Miner Tag Decoder and Validator (R2.1 - R2.7)
char checkCharOf(string tag);
int decodeTag(string raw, string *clean, string *mine, int *emp, char *shift, int *skill, char *check);
int tagEmp(string tag);
int tagSkill(string tag);
char tagShift(string tag);
void decodeTagMenu();

// Module 03: Worker Registry (R3.1 - R3.7)
void freeWorkers(string *&tags, string *&names, int *&hours, string *&meds, int &count);
void loadWorkers(string *&tags, string *&names, int *&hours, string *&meds, int &count);
void saveWorkers(string *tags, string *names, int *hours, string *meds, int count);
string displayName(string name);
void printWorkerRow(string *tags, string *names, int *hours, string *meds, int i);
void showWorkers(string *tags, string *names, int *hours, string *meds, int count);
int findWorker(string *tags, int count, string tag);
void insertWorkerAt(string *&tags, string *&names, int *&hours, string *&meds, int &count, int pos, string t, string n, int h, string m);
void removeWorkerAt(string *tags, string *names, int *hours, string *meds, int &count, int pos);
void addWorker(string user, string date, string *&tags, string *&names, int *&hours, string *&meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount);
void editWorker(int field, string user, string date, string *tags, string *names, int *hours, string *meds, int count, string undoRec[][UNDO_FIELDS], int *undoCount);
void deleteWorker(string user, string date, string *tags, string *names, int *hours, string *meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount);

// Module 04: Worker Search (R4.1 - R4.6)
bool nameContains(string name, string part);
bool patternMatchR(string pattern, int p, string text, int t);
void searchMenu(string today, string *tags, string *names, int *hours, string *meds, int count);

// Module 05: Methane Gas Monitor (R5.1 - R5.8)
int repairSection(double row[], bool fixedR[]);
int gasStatusOf(double row[], int fails);
void sectionStats(double row[], double *mn, double *mx, double *avg);
string pictureOf(double row[], bool fixedR[]);
void mostDangerous(double gas[][NUM_READINGS], bool fixedR[][NUM_READINGS], int *slot, double *value, int *section);
bool loadGas(double gas[][NUM_READINGS], bool fixedR[][NUM_READINGS], int fails[], int gasStat[]);
int sectionStatus(int sectionNo, int gasStat[]);
void showGasMonitor();

// Module 06: Worker Fitness Check (R6.1 - R6.5)
int dayOfYear(string ddmm);
int daysSinceMedical(string med, string today);
int fitnessOf(int hours, string med, string today);
bool isEligible(int status);
void showFitness(string today, char shift, string *tags, string *names, int *hours, string *meds, int count);

// Module 07: Section Registry and Crew Demand (R7.1 - R7.5)
bool loadSections(string sName[], int depth[], int tons[], int score[]);
void sortPriority(int score[], int depth[], int *order);
bool loadRequests(int demand[][NUM_SKILLS]);
void showSections();

// Module 10: Escape Route Planner (R10.1 - R10.6)
bool loadTunnels(int tun[][NUM_JUNCTIONS]);
void escapeR(int tun[][NUM_JUNCTIONS], int gasStat[], int cur, bool visited[], int path[], int len, int dist, int *count, int best[], int *bestLen, int *bestDist, double *bestTime);
void planEscapes(int tun[][NUM_JUNCTIONS], int gasStat[], int ePath[][NUM_JUNCTIONS], int eLen[], int eDist[], int eCount[], int eFlag[], double eTime[]);
void printEscapes(ostream &out, string date, string sName[], int gasStat[], int ePath[][NUM_JUNCTIONS], int eLen[], int eDist[], int eCount[], int eFlag[], double eTime[]);
bool loadMine(string sName[], int depth[], int gasStat[], int order[], int demand[][NUM_SKILLS], int eFlag[], double eTime[], string date, bool show);
void showEscapes(string date);

// Module 08: Crew Assignment Engine (R8.1 - R8.9)
int pickWorker(string *tags, int *hours, int count, int *state, int skill, bool most);
int skipReason(int s, int gasStat[], int eFlag[], int demand[][NUM_SKILLS]);
void staffSection(int s, int gasStat[], int eFlag[], int demand[][NUM_SKILLS], string *tags, int *hours, int count, int *state, int given[][NUM_SKILLS], int reqStat[][NUM_SKILLS], int crewStat[], int crewTotal[]);
void printCrew(ostream &out, string date, char shift, string sName[], int order[], int demand[][NUM_SKILLS], int given[][NUM_SKILLS], int reqStat[][NUM_SKILLS], int crewStat[], int crewTotal[], string *tags, string *names, int count, int *state, int standby[]);
void buildPart1(char shift, string *tags, string *names, int count, int *state, string partNames[][PART1_COLS], int partCnt[][PART1_COLS]);
bool assignCrews(string user, string date, char shift, string *tags, string *names, int *hours, string *meds, int count, int given[][NUM_SKILLS], int crewStat[], int crewTotal[], string partNames[][PART1_COLS], int partCnt[][PART1_COLS]);

// Module 09: Oxygen Cylinder Planner (R9.1 - R9.6)
void oxyPack(int need, int type, int counts[], int used, int total, int best[], int *fewest, int *bestExtra);
void bestCylinders(int need, int best[], int *cylinders, int *extra);
void oxygenPlan(bool assigned, int crewStat[], int crewTotal[]);
void cylinderCalculator();

// Module 11: Shift Log and Undo (R11.1 - R11.5)
void addPending(string pend[], int *pendCount, string user, string action, string details);
string lastLogLine();
void writeLog(string date, string body);
void flushPending(string pend[], int *pendCount, string date);
void pushUndo(string undoRec[][UNDO_FIELDS], int *undoCount, string type, string user, string tag, string name, int hours, string med, int pos);
void undoChange(string user, string date, string *&tags, string *&names, int *&hours, string *&meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount);
void showLog();

// Module 12: Shift Report and Rankings (R12.1 - R12.7)
void sortByFill(int *idx, int m, double rate[], int depth[]);
void sortByHours(int *idx, int m, string *tags, int *hours);
void printReport(ostream &out, string date, char shift, string sName[], int depth[], int gasStat[], int eFlag[], double eTime[], int demand[][NUM_SKILLS], int given[][NUM_SKILLS], int crewStat[], int crewTotal[], string partNames[][PART1_COLS], int partCnt[][PART1_COLS], string *tags, string *names, int *hours, int count);
void generateReport(string user, string date, char shift, string *tags, string *names, int *hours, int count, bool assigned, int given[][NUM_SKILLS], int crewStat[], int crewTotal[], string partNames[][PART1_COLS], int partCnt[][PART1_COLS]);

// Main Menu Integration (I.1 - I.4)
bool allowed(char role, int option);
void showMenu(char role);
void runSession(string user, char role, string uName[], string uPass[], char uRole[], int uFail[], int *uCount, string pend[], int *pendCount, string *&tags, string *&names, int *&hours, string *&meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount);

// [I.2, I.4, R3.2] Purpose: Program entry point; loads users, loops login/session, flushes logs, and frees dynamic memory.
// Params: None. | Returns: 0 on normal exit.
int main() {
    string uName[MAX_USERS], uPass[MAX_USERS], pend[MAX_PENDING], undoRec[UNDO_MAX][UNDO_FIELDS], who;
    char uRole[MAX_USERS], role;
    int uFail[MAX_USERS], pendCount = 0, runFails = 0, wCount = 0, undoCount = 0, *hours = nullptr;
    string *tags = nullptr, *names = nullptr, *meds = nullptr;
    int uCount = loadUsers(uName, uPass, uRole, uFail);
    while (loginScreen(uName, uPass, uRole, uFail, uCount, &runFails, pend, &pendCount, &who, &role))
        runSession(who, role, uName, uPass, uRole, uFail, &uCount, pend, &pendCount, tags, names, hours, meds, wCount, undoRec, &undoCount);
    flushPending(pend, &pendCount, lastLogLine().substr(0, DATE_LEN));
    freeWorkers(tags, names, hours, meds, wCount);
    return 0;
}

// ========================================
// Helper Functions
// ========================================
// Purpose: Removes leading and trailing whitespace from a string.
// Params: s - input string. | Returns: Trimmed string.
string trimStr(string s) {
    int a = 0, b = (int)s.size() - 1;
    while (a <= b && isspace(s[a])) a++;
    while (b >= a && isspace(s[b])) b--;
    return s.substr(a, b - a + 1);
}

// Purpose: Converts all letters in a string to uppercase.
// Params: s - input string. | Returns: Uppercase string.
string upperStr(string s) {
    for (int i = 0; i < (int)s.size(); i++) s[i] = toupper(s[i]);
    return s;
}

// Purpose: Converts all letters in a string to lowercase.
// Params: s - input string. | Returns: Lowercase string.
string lowerStr(string s) {
    for (int i = 0; i < (int)s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

// Purpose: Prompts and reads a full line safely from standard input.
// Params: prompt - prompt text; out - output line ref. | Returns: true on success, false on EOF.
bool readLine(string prompt, string &out) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    if (!out.empty() && out[out.size() - 1] == '\r') out.erase(out.size() - 1);
    return true;
}

// [I.3] Purpose: Validates and converts a non-negative integer string safely.
// Params: s - input string; value - output int ref. | Returns: true if valid whole number.
bool toInt(string s, int &value) {
    s = trimStr(s);
    if (s.empty() || s.size() > 9) return false;
    value = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (!isdigit(s[i])) return false;
        value = value * 10 + (s[i] - '0');
    }
    return true;
}

// [I.3] Purpose: Reads a whole number from console without crashing on letters or blank lines.
// Params: prompt - prompt text; value - output int ref. | Returns: true if valid integer entered.
bool readInt(string prompt, int &value) {
    string s;
    if (!readLine(prompt, s)) return false;
    if (toInt(s, value)) return true;
    cout << "Please type a whole number.\n";
    return false;
}

// Purpose: Splits a line into whitespace-separated words without using <sstream>.
// Params: line - input text; words - output array; maxWords - max capacity. | Returns: Word count.
int splitWords(string line, string words[], int maxWords) {
    int count = 0; string cur = ""; line += " ";
    for (int i = 0; i < (int)line.size(); i++) {
        if (!isspace(line[i])) { cur += line[i]; continue; }
        if (cur.empty()) continue;
        if (count < maxWords) words[count] = cur;
        count++; cur = "";
    }
    return count;
}

// Purpose: Prints all lines of a text file to console, or reports if file is missing.
// Params: name - file path. | Returns: void.
void showFile(string name) {
    ifstream in(name.c_str());
    if (!in) { cout << name << " not found.\n"; return; }
    string line;
    while (getline(in, line)) cout << line << "\n";
}

// ========================================
// Module 01: User Login and Shift Entry (R1.1 - R1.8)
// ========================================
// [R1.1] Purpose: Reads users.txt into parallel arrays (username, encoded password, role, failed attempts).
// Params: uName, uPass, uRole, uFail - parallel user arrays. | Returns: Number of users loaded.
int loadUsers(string uName[], string uPass[], char uRole[], int uFail[]) {
    ifstream in(USERS_FILE.c_str());
    if (!in) { cout << USERS_FILE << " not found.\n"; return 0; }
    int n = 0; string line, w[4];
    while (n < MAX_USERS && getline(in, line)) {
        if (splitWords(line, w, 4) != 4 || !toInt(w[3], uFail[n])) continue;
        uName[n] = w[0]; uPass[n] = w[1]; uRole[n] = w[2][0];
        n++;
    }
    return n;
}

// [R1.1, R1.3] Purpose: Rewrites all user records immediately back to users.txt.
// Params: uName, uPass, uRole, uFail - user arrays; uCount - total users. | Returns: void.
void saveUsers(string uName[], string uPass[], char uRole[], int uFail[], int uCount) {
    ofstream out(USERS_FILE.c_str());
    for (int i = 0; i < uCount; i++)
        out << uName[i] << " " << uPass[i] << " " << uRole[i] << " " << uFail[i] << "\n";
}

// [R1.2] Purpose: Encodes password: reverse -> swap letter case -> replace digit d with (9 - d); symbols unchanged.
// Params: plain - plain password. | Returns: Encoded password string.
string encodePassword(string plain) {
    string r = "";
    for (int i = (int)plain.size() - 1; i >= 0; i--) {
        char c = plain[i];
        if (isupper(c)) c = tolower(c);
        else if (islower(c)) c = toupper(c);
        else if (isdigit(c)) c = '0' + DIGIT_FLIP - (c - '0');
        r += c;
    }
    return r;
}

// [R1.5] Purpose: Checks password policy (10-16 chars, starts with letter, 2+ digits, !&*?, no spaces, no 3-in-a-row, no username).
// Params: pass - password; user - username. | Returns: Empty string if valid, or error message.
string policyError(string pass, string user) {
    int len = pass.size(), digits = 0, run = 1; bool special = false;
    if (len < PASS_MIN_LEN || len > PASS_MAX_LEN) return "must be 10 to 16 characters";
    if (!isalpha(pass[0])) return "must begin with a letter";
    for (int i = 0; i < len; i++) {
        if (pass[i] == ' ') return "must not contain spaces";
        if (isdigit(pass[i])) digits++;
        if (PASS_SPECIALS.find(pass[i]) != string::npos) special = true;
        run = (i > 0 && pass[i] == pass[i - 1]) ? run + 1 : 1;
        if (run >= MAX_SAME_RUN) return "a character is repeated three times in a row";
    }
    if (digits < PASS_MIN_DIGITS) return "needs at least two digits";
    if (!special) return "needs at least one of ! & * ?";
    if (lowerStr(pass).find(lowerStr(user)) != string::npos) return "contains the username";
    return "";
}

// [R1.1, R1.3, R1.4] Purpose: Finds a user's index by exact username match.
// Params: uName - username array; uCount - user count; name - target username. | Returns: Index or -1.
int findUser(string uName[], int uCount, string name) {
    for (int i = 0; i < uCount; i++)
        if (uName[i] == name) return i;
    return -1;
}

// [R1.2, R1.3, R1.4] Purpose: Verifies login, tracks wrong attempts, locks at 4 fails, resets to 0 on success, queues pending logs.
// Params: user arrays, uCount, name, pass, runFails ptr, pend buffer & count ptr. | Returns: User index or -1.
int tryLogin(string uName[], string uPass[], char uRole[], int uFail[], int uCount, string name, string pass, int *runFails, string pend[], int *pendCount) {
    int i = findUser(uName, uCount, name);
    if (i < 0 || uFail[i] >= MAX_ATTEMPTS) {
        (*runFails)++;
        cout << (i < 0 ? "Refused: no such user.\n" : "Refused: account locked.\n");
        addPending(pend, pendCount, name, "LOGIN-FAIL", i < 0 ? "unknown user" : "account locked");
        return -1;
    }
    if (encodePassword(pass) != uPass[i]) {
        uFail[i]++; (*runFails)++; saveUsers(uName, uPass, uRole, uFail, uCount);
        if (uFail[i] >= MAX_ATTEMPTS) {
            cout << "Wrong password. The account is now locked.\n";
            addPending(pend, pendCount, name, "LOCKED", "too many wrong passwords");
        } else {
            cout << "Wrong password. Attempts left: " << MAX_ATTEMPTS - uFail[i] << "\n";
            addPending(pend, pendCount, name, "LOGIN-FAIL", "wrong password");
        }
        return -1;
    }
    uFail[i] = 0; saveUsers(uName, uPass, uRole, uFail, uCount);
    cout << "Login accepted. Welcome, " << name << ".\n";
    addPending(pend, pendCount, name, "LOGIN", string("role ") + uRole[i]);
    return i;
}

// [R1.4, R1.6] Purpose: Runs login loop until success or 6 total failed tries; forces password change if old password breaks policy.
// Params: user arrays, uCount, runFails ptr, pend logs, output ptrs who & role. | Returns: true on login, false on exit.
bool loginScreen(string uName[], string uPass[], char uRole[], int uFail[], int uCount, int *runFails, string pend[], int *pendCount, string *who, char *role) {
    cout << "\n========== MINE GUARD LOGIN ==========\n";
    while (*runFails < MAX_RUN_FAILS) {
        string name, pass, np;
        if (!readLine("Username: ", name) || !readLine("Password: ", pass)) return false;
        int i = tryLogin(uName, uPass, uRole, uFail, uCount, trimStr(name), pass, runFails, pend, pendCount);
        if (i < 0) continue;
        if (policyError(pass, uName[i]) != "") {
            cout << "Your password breaks the policy. Set a new one.\n";
            while (true) {
                if (!readLine("New password: ", np)) return false;
                string err = policyError(np, uName[i]);
                if (err == "") break;
                cout << "Refused: " << err << ".\n";
            }
            uPass[i] = encodePassword(np); saveUsers(uName, uPass, uRole, uFail, uCount);
            cout << "Password changed.\n";
            addPending(pend, pendCount, uName[i], "PASSWORD-CHANGE", "forced change");
        }
        *who = uName[i]; *role = uRole[i];
        return true;
    }
    cout << "Too many failed tries. MineGuard is closing.\n";
    return false;
}

// [R1.8] Purpose: Validates DDMM date (month 01-12, valid day for month, Feb = 28).
// Params: d - 4-digit date string. | Returns: true if valid date.
bool validDate(string d) {
    if ((int)d.size() != DATE_LEN) return false;
    for (int i = 0; i < DATE_LEN; i++)
        if (!isdigit(d[i])) return false;
    int dd = (d[0] - '0') * 10 + (d[1] - '0'); int mm = (d[2] - '0') * 10 + (d[3] - '0');
    return mm >= 1 && mm <= NUM_MONTHS && dd >= 1 && dd <= MONTH_DAYS[mm - 1];
}

// [R1.8] Purpose: Prompts repeatedly until a valid DDMM date is entered.
// Params: date - output pointer. | Returns: true on success, false on EOF.
bool askDate(string *date) {
    string d;
    while (true) {
        if (!readLine("Today's date (DDMM): ", d)) return false;
        d = trimStr(d);
        if (validDate(d)) break;
        cout << "Invalid date.\n";
    }
    *date = d;
    cout << "Date accepted.\n";
    return true;
}

// [R1.8] Purpose: Prompts repeatedly until shift A, B, or C (case-insensitive) is entered.
// Params: shift - output pointer. | Returns: true on success, false on EOF.
bool askShift(char *shift) {
    string s;
    while (true) {
        if (!readLine("Shift (A, B or C): ", s)) return false;
        s = upperStr(trimStr(s));
        if (s.size() == 1 && SHIFT_LETTERS.find(s[0]) != string::npos) break;
        cout << "Invalid shift.\n";
    }
    *shift = s[0];
    cout << "Shift accepted.\n";
    return true;
}

// [R1.7] Purpose: Safety Officer only: validates and adds a new user (4-10 alnum unique username, policy password, O/S/G role).
// Params: user, date, user arrays, uCount ptr. | Returns: void.
void addUser(string user, string date, string uName[], string uPass[], char uRole[], int uFail[], int *uCount) {
    string name, pass, r;
    if (*uCount >= MAX_USERS || !readLine("New username: ", name)) return;
    name = trimStr(name);
    bool ok = (int)name.size() >= UNAME_MIN_LEN && (int)name.size() <= UNAME_MAX_LEN && findUser(uName, *uCount, name) < 0;
    for (int i = 0; i < (int)name.size(); i++)
        if (!isalnum(name[i])) ok = false;
    if (!ok) { cout << "Refused: username must be 4 to 10 letters and digits, and unique.\n"; return; }
    if (!readLine("Password: ", pass)) return;
    string err = policyError(pass, name);
    if (err != "") { cout << "Refused: " << err << ".\n"; return; }
    if (!readLine("Role (O, S or G): ", r)) return;
    r = upperStr(trimStr(r));
    if (r.size() != 1 || ROLE_LETTERS.find(r[0]) == string::npos) { cout << "Refused: invalid role.\n"; return; }
    uName[*uCount] = name; uPass[*uCount] = encodePassword(pass); uRole[*uCount] = r[0]; uFail[*uCount] = 0;
    (*uCount)++; saveUsers(uName, uPass, uRole, uFail, *uCount);
    cout << "User added.\n";
    writeLog(date, user + " > USER-ADD > " + name);
}

// [R1.7] Purpose: Safety Officer only: resets a user's failed attempts to 0, saves users.txt, and logs UNLOCK.
// Params: user, date, user arrays, uCount. | Returns: void.
void unlockUser(string user, string date, string uName[], string uPass[], char uRole[], int uFail[], int uCount) {
    string name;
    if (!readLine("Username to unlock: ", name)) return;
    int i = findUser(uName, uCount, trimStr(name));
    if (i < 0) { cout << "No such user.\n"; return; }
    uFail[i] = 0; saveUsers(uName, uPass, uRole, uFail, uCount);
    cout << uName[i] << " unlocked.\n";
    writeLog(date, user + " > UNLOCK > " + uName[i]);
}

// [R1.7] Purpose: Safety Officer only: lists username, role, and failed attempts without showing passwords.
// Params: uName, uRole, uFail - user arrays; uCount - total users. | Returns: void.
void listUsers(string uName[], char uRole[], int uFail[], int uCount) {
    cout << left << setw(12) << "Username" << setw(16) << "Role" << "Attempts\n";
    for (int i = 0; i < uCount; i++) {
        string r = uRole[i] == 'O' ? "Safety Officer" : (uRole[i] == 'S' ? "Supervisor" : "Guest");
        cout << left << setw(12) << uName[i] << setw(16) << r << uFail[i] << "\n";
    }
}

// ========================================
// Module 02: Miner Tag Decoder and Validator (R2.1 - R2.7)
// ========================================
// [R2.3] Purpose: Computes mod-11 weighted check char ('0'-'9' or 'X') from the 4 employee digits + skill digit.
// Params: tag - normalized 13-char tag. | Returns: Expected check character.
char checkCharOf(string tag) {
    int sum = 0;
    for (int i = 0; i < EMP_LEN; i++) sum += (tag[EMP_POS + i] - '0') * (i + 1);
    sum += (tag[SKILL_POS] - '0') * (EMP_LEN + 1); int r = sum % CHECK_MOD;
    return r == CHECK_TEN ? 'X' : (char)('0' + r);
}

// [R2.1 - R2.6] Purpose: Normalizes & validates tag in order (FORMAT, MINE, EMPLOYEE, SHIFT, SKILL, CHECK); outputs parts via pointers.
// Params: raw - input tag; clean, mine, emp, shift, skill, check - output pointers. | Returns: TAG_OK or first error code.
int decodeTag(string raw, string *clean, string *mine, int *emp, char *shift, int *skill, char *check) {
    string t = upperStr(trimStr(raw)); *clean = t;
    if ((int)t.size() != TAG_LEN || t[HYPHEN_1] != '-' || t[HYPHEN_2] != '-' || t[HYPHEN_3] != '-') return ERR_FORMAT;
    *mine = t.substr(0, HYPHEN_1);
    for (int i = 0; i < HYPHEN_1; i++)
        if (!isalpha(t[i])) return ERR_MINE;
    if (!toInt(t.substr(EMP_POS, EMP_LEN), *emp) || *emp < EMP_MIN || *emp > EMP_MAX) return ERR_EMPLOYEE;
    *shift = t[SHIFT_POS];
    if (SHIFT_LETTERS.find(*shift) == string::npos) return ERR_SHIFT;
    *skill = t[SKILL_POS] - '0';
    if (*skill < 1 || *skill > NUM_SKILLS) return ERR_SKILL;
    *check = checkCharOf(t);
    if (t[CHECK_POS] != *check) return ERR_CHECK;
    return TAG_OK;
}

// [R2.2] Purpose: Extracts the 4-digit employee number from a valid tag.
// Params: tag - valid miner tag. | Returns: Employee number.
int tagEmp(string tag) {
    int e = 0; toInt(tag.substr(EMP_POS, EMP_LEN), e);
    return e;
}

// [R2.2] Purpose: Extracts the skill level (1-5) from a valid tag.
// Params: tag - valid miner tag. | Returns: Skill level int.
int tagSkill(string tag) { return tag[SKILL_POS] - '0'; }

// [R2.2] Purpose: Extracts the shift letter (A, B, or C) from a valid tag.
// Params: tag - valid miner tag. | Returns: Shift char.
char tagShift(string tag) { return tag[SHIFT_POS]; }

// [R2.5, R2.7] Purpose: Prompts for a tag and displays decoded mine/employee/shift/skill name or first error.
// Params: None. | Returns: void.
void decodeTagMenu() {
    string raw, clean, mine; int emp, skill; char shift, check;
    if (!readLine("Tag: ", raw)) return;
    int err = decodeTag(raw, &clean, &mine, &emp, &shift, &skill, &check);
    if (err == TAG_OK)
        cout << "Valid: Mine " << mine << ", Employee " << emp << ", Shift " << shift << ", " << SKILL_NAMES[skill - 1] << "\nSaved as " << clean << "\n";
    else if (err == ERR_CHECK)
        cout << "CHECK error, should be " << check << "\n";
    else
        cout << TAG_RESULTS[err] << " error\n";
}

// ========================================
// Module 03: Worker Registry (R3.1 - R3.7)
// ========================================
// [R3.2] Purpose: Frees dynamically allocated parallel worker arrays using delete[] and resets count to 0.
// Params: tags, names, hours, meds - pointer refs; count - count ref. | Returns: void.
void freeWorkers(string *&tags, string *&names, int *&hours, string *&meds, int &count) {
    delete[] tags; delete[] names; delete[] hours; delete[] meds;
    tags = names = meds = nullptr; hours = nullptr; count = 0;
}

// [R3.1, R3.2, R3.3] Purpose: Allocates dynamic worker arrays with new, validates tags via M02, logs invalid/DUPLICATE lines to rejected.txt.
// Params: tags, names, hours, meds - pointer refs; count - count ref. | Returns: void.
void loadWorkers(string *&tags, string *&names, int *&hours, string *&meds, int &count) {
    freeWorkers(tags, names, hours, meds, count);
    ifstream in(WORKERS_FILE.c_str());
    ofstream rej(REJECTED_FILE.c_str()); string line, w[4], clean, mine;
    int n = 0, rejected = 0, emp, skill, h; char shift, check;
    if (!in || !getline(in, line) || !toInt(line, n)) { cout << WORKERS_FILE << " is missing or has no count.\n"; n = 0; }
    tags = new string[n]; names = new string[n]; hours = new int[n]; meds = new string[n];
    for (int i = 0; i < n && getline(in, line); i++) {
        int err = ERR_FORMAT;
        if (splitWords(line, w, 4) == 4 && toInt(w[2], h) && validDate(w[3]))
            err = decodeTag(w[0], &clean, &mine, &emp, &shift, &skill, &check);
        string reason = TAG_RESULTS[err];
        if (err == TAG_OK && findWorker(tags, count, clean) >= 0) reason = "DUPLICATE";
        if (reason != "VALID") { rej << line << " -> " << reason << "\n"; rejected++; continue; }
        tags[count] = clean; names[count] = w[1]; hours[count] = h; meds[count] = w[3];
        count++;
    }
    cout << count << " workers loaded, " << rejected << " lines rejected.\n";
}

// [R3.6] Purpose: Rewrites workers.txt immediately with updated count and underscore-separated names.
// Params: tags, names, hours, meds - worker arrays; count - worker count. | Returns: void.
void saveWorkers(string *tags, string *names, int *hours, string *meds, int count) {
    ofstream out(WORKERS_FILE.c_str());
    out << count << "\n";
    for (int i = 0; i < count; i++)
        out << tags[i] << " " << names[i] << " " << hours[i] << " " << meds[i] << "\n";
}

// [R3.4] Purpose: Replaces underscores with spaces for clean worker table display.
// Params: name - stored name. | Returns: Display name string.
string displayName(string name) {
    for (int i = 0; i < (int)name.size(); i++)
        if (name[i] == '_') name[i] = ' ';
    return name;
}

// [R3.4] Purpose: Prints one aligned worker table row with spaces in name and DD/MM medical date.
// Params: tags, names, hours, meds - worker arrays; i - worker index. | Returns: void.
void printWorkerRow(string *tags, string *names, int *hours, string *meds, int i) {
    cout << left << setw(15) << tags[i] << setw(18) << displayName(names[i]) << setw(7) << tagShift(tags[i])
         << setw(10) << SKILL_NAMES[tagSkill(tags[i]) - 1] << setw(7) << hours[i]
         << meds[i].substr(0, 2) << "/" << meds[i].substr(2, 2) << "\n";
}

// [R3.4] Purpose: Prints worker table header and all loaded worker rows.
// Params: tags, names, hours, meds - worker arrays; count - worker count. | Returns: void.
void showWorkers(string *tags, string *names, int *hours, string *meds, int count) {
    cout << left << setw(15) << "Tag" << setw(18) << "Name" << setw(7) << "Shift" << setw(10) << "Skill" << setw(7) << "Hours" << "Medical\n";
    for (int i = 0; i < count; i++) printWorkerRow(tags, names, hours, meds, i);
}

// [R3.3, R3.5] Purpose: Finds a worker index by exact uppercase tag match.
// Params: tags - tag array ptr; count - worker count; tag - target tag. | Returns: Index or -1.
int findWorker(string *tags, int count, string tag) {
    for (int i = 0; i < count; i++)
        if (tags[i] == tag) return i;
    return -1;
}

// [R3.5] Purpose: Grows dynamic worker arrays by 1 using new, copies records, inserts at pos, and frees old arrays with delete[].
// Params: worker array pointer refs, count ref, pos, t, n, h, m. | Returns: void.
void insertWorkerAt(string *&tags, string *&names, int *&hours, string *&meds, int &count, int pos, string t, string n, int h, string m) {
    string *nt = new string[count + 1], *nn = new string[count + 1], *nm = new string[count + 1];
    int *nh = new int[count + 1];
    for (int i = 0, j = 0; i <= count; i++) {
        if (i == pos) { nt[i] = t; nn[i] = n; nh[i] = h; nm[i] = m; continue; }
        nt[i] = tags[j]; nn[i] = names[j]; nh[i] = hours[j]; nm[i] = meds[j];
        j++;
    }
    delete[] tags; delete[] names; delete[] hours; delete[] meds;
    tags = nt; names = nn; hours = nh; meds = nm;
    count++;
}

// [R3.5] Purpose: Deletes worker at pos by shifting elements left and decrementing count.
// Params: worker arrays, count ref, pos. | Returns: void.
void removeWorkerAt(string *tags, string *names, int *hours, string *meds, int &count, int pos) {
    for (int i = pos; i < count - 1; i++) {
        tags[i] = tags[i + 1]; names[i] = names[i + 1]; hours[i] = hours[i + 1]; meds[i] = meds[i + 1];
    }
    count--;
}

// [R3.5, R3.6, R3.7] Purpose: Validates & adds a worker (growing arrays), saves workers.txt, pushes Undo, and logs ADD.
// Params: user, date, worker array refs, count ref, undoRec, undoCount ptr. | Returns: void.
void addWorker(string user, string date, string *&tags, string *&names, int *&hours, string *&meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount) {
    string raw, clean, mine, name, med; int emp, skill, h; char shift, check;
    if (!readLine("Tag: ", raw)) return;
    int err = decodeTag(raw, &clean, &mine, &emp, &shift, &skill, &check);
    if (err != TAG_OK) { cout << "Refused: " << TAG_RESULTS[err] << " error.\n"; return; }
    if (findWorker(tags, count, clean) >= 0) { cout << "Refused: DUPLICATE.\n"; return; }
    if (!readLine("Name: ", name) || !readInt("Hours this week: ", h) || !readLine("Last medical (DDMM): ", med)) return;
    name = trimStr(name);
    for (int i = 0; i < (int)name.size(); i++)
        if (name[i] == ' ') name[i] = '_';
    med = trimStr(med);
    if (name.empty() || !validDate(med)) { cout << "Refused: invalid name or date.\n"; return; }
    insertWorkerAt(tags, names, hours, meds, count, count, clean, name, h, med);
    saveWorkers(tags, names, hours, meds, count);
    pushUndo(undoRec, undoCount, "ADD", user, clean, name, h, med, count - 1);
    writeLog(date, user + " > ADD > " + clean + " " + name);
    cout << "Worker added.\n";
}

// [R3.5, R3.6, R3.7] Purpose: Edits hours (field=0) or medical date (field=1), saves workers.txt, pushes Undo, and logs EDIT.
// Params: field, user, date, worker arrays, count, undoRec, undoCount ptr. | Returns: void.
void editWorker(int field, string user, string date, string *tags, string *names, int *hours, string *meds, int count, string undoRec[][UNDO_FIELDS], int *undoCount) {
    string t, med; int h = 0;
    if (!readLine("Worker tag: ", t)) return;
    int i = findWorker(tags, count, upperStr(trimStr(t)));
    if (i < 0) { cout << "No worker with that tag.\n"; return; }
    if (field == 0 && !readInt("New hours this week: ", h)) return;
    if (field == 1) {
        if (!readLine("New medical date (DDMM): ", med)) return;
        med = trimStr(med);
        if (!validDate(med)) { cout << "Invalid date.\n"; return; }
    }
    pushUndo(undoRec, undoCount, "EDIT", user, tags[i], names[i], hours[i], meds[i], i);
    if (field == 0) {
        writeLog(date, user + " > EDIT > " + tags[i] + " hours " + to_string(hours[i]) + " -> " + to_string(h));
        cout << displayName(names[i]) << ": hours changed from " << hours[i] << " to " << h << ".\n";
        hours[i] = h;
    } else {
        writeLog(date, user + " > EDIT > " + tags[i] + " medical " + meds[i] + " -> " + med);
        cout << displayName(names[i]) << ": medical date changed to " << med << ".\n";
        meds[i] = med;
    }
    saveWorkers(tags, names, hours, meds, count);
}

// [R3.5, R3.6, R3.7] Purpose: Deletes a worker, saves workers.txt, pushes Undo, and logs DELETE.
// Params: user, date, worker arrays, count ref, undoRec, undoCount ptr. | Returns: void.
void deleteWorker(string user, string date, string *tags, string *names, int *hours, string *meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount) {
    string t;
    if (!readLine("Worker tag: ", t)) return;
    int i = findWorker(tags, count, upperStr(trimStr(t)));
    if (i < 0) { cout << "No worker with that tag.\n"; return; }
    pushUndo(undoRec, undoCount, "DELETE", user, tags[i], names[i], hours[i], meds[i], i);
    writeLog(date, user + " > DELETE > " + tags[i] + " " + names[i]);
    cout << "Worker " << tags[i] << " (" << displayName(names[i]) << ") deleted.\n";
    removeWorkerAt(tags, names, hours, meds, count, i);
    saveWorkers(tags, names, hours, meds, count);
}

// ========================================
// Module 04: Worker Search (R4.1 - R4.6)
// ========================================
// [R4.1] Purpose: Case-insensitive substring match treating spaces as underscores using manual loop (NO std::string::find()).
// Params: name - stored name; part - search text. | Returns: true if matched.
bool nameContains(string name, string part) {
    name = lowerStr(name); part = lowerStr(part);
    for (int i = 0; i < (int)part.size(); i++)
        if (part[i] == ' ') part[i] = '_';
    for (int i = 0; i + (int)part.size() <= (int)name.size(); i++) {
        int j = 0;
        while (j < (int)part.size() && name[i + j] == part[j]) j++;
        if (j == (int)part.size()) return true;
    }
    return false;
}

// [R4.2, R4.3] Purpose: Mandatory Recursive Function #1 - full-tag wildcard matcher (# digit, ? any char, * 0+ chars, case-insensitive).
// Params: pattern, p - pattern index, text, t - text index. | Returns: true if full tag matches.
bool patternMatchR(string pattern, int p, string text, int t) {
    if (p == (int)pattern.size()) return t == (int)text.size();
    char c = toupper(pattern[p]);
    if (c == '*') return patternMatchR(pattern, p + 1, text, t) || (t < (int)text.size() && patternMatchR(pattern, p, text, t + 1));
    if (t == (int)text.size()) return false;
    if (c == '#') return isdigit(text[t]) && patternMatchR(pattern, p + 1, text, t + 1);
    if (c == '?' || c == toupper(text[t])) return patternMatchR(pattern, p + 1, text, t + 1);
    return false;
}

// [R4.1 - R4.6] Purpose: Runs 4-mode worker search (name, pattern, skill, fitness) and prints aligned table + match count.
// Params: today, worker arrays, count. | Returns: void.
void searchMenu(string today, string *tags, string *names, int *hours, string *meds, int count) {
    int type, found = 0; string key;
    cout << "1. Name part  2. Tag pattern  3. Skill name  4. Fitness status\n";
    if (!readInt("Search by: ", type) || !readLine("Search text: ", key)) return;
    key = trimStr(key);
    for (int i = 0; i < count; i++) {
        bool hit = false;
        if (type == 1) hit = nameContains(names[i], key);
        else if (type == 2) hit = patternMatchR(key, 0, tags[i], 0);
        else if (type == 3) hit = lowerStr(SKILL_NAMES[tagSkill(tags[i]) - 1]) == lowerStr(key);
        else if (type == 4) hit = FIT_NAMES[fitnessOf(hours[i], meds[i], today)] == upperStr(key);
        if (!hit) continue;
        if (found == 0) showWorkers(tags, names, hours, meds, 0);
        printWorkerRow(tags, names, hours, meds, i); found++;
    }
    if (found == 0) cout << "No worker matches.\n";
    else cout << found << " match(es).\n";
}

// ========================================
// Module 05: Methane Gas Monitor (R5.1 - R5.8)
// ========================================
// [R5.2] Purpose: Repairs -1 sensor failures using previous repaired reading (or first valid reading if slot 0 failed).
// Params: row - 8 gas readings; fixedR - repair flags. | Returns: Number of failed readings.
int repairSection(double row[], bool fixedR[]) {
    int fails = 0;
    for (int j = 0; j < NUM_READINGS; j++) {
        fixedR[j] = (row[j] == FAILED_READING);
        if (fixedR[j]) fails++;
    }
    for (int j = 0; j < NUM_READINGS; j++) {
        if (!fixedR[j]) continue;
        if (j > 0) { row[j] = row[j - 1]; continue; }
        int k = 1;
        while (k < NUM_READINGS && fixedR[k]) k++;
        row[j] = (k < NUM_READINGS) ? row[k] : 0;
    }
    return fails;
}

// [R5.3, R5.4] Purpose: Classifies section: >=3 fails SENSOR-FAIL; >2.5 or 2 consecutive >1.5 CLOSED; >=1.0 RESTRICTED; else OPEN.
// Params: row - repaired readings; fails - failed count. | Returns: Gas status code.
int gasStatusOf(double row[], int fails) {
    if (fails >= SENSOR_FAIL_LIMIT) return GAS_SENSOR;
    int run = 0; bool restricted = false;
    for (int j = 0; j < NUM_READINGS; j++) {
        if (row[j] > CLOSE_LEVEL) return GAS_CLOSED;
        run = (row[j] > HIGH_LEVEL) ? run + 1 : 0;
        if (run >= HIGH_RUN) return GAS_CLOSED;
        if (row[j] >= RESTRICT_LEVEL) restricted = true;
    }
    return restricted ? GAS_RESTRICTED : GAS_OPEN;
}

// [R5.5] Purpose: Computes min, max, and average of 8 repaired readings and returns them via pointer parameters.
// Params: row - repaired readings; mn, mx, avg - output pointers. | Returns: void.
void sectionStats(double row[], double *mn, double *mx, double *avg) {
    *mn = *mx = row[0]; double sum = 0;
    for (int j = 0; j < NUM_READINGS; j++) {
        if (row[j] < *mn) *mn = row[j];
        if (row[j] > *mx) *mx = row[j];
        sum += row[j];
    }
    *avg = sum / NUM_READINGS;
}

// [R5.6] Purpose: Builds 8-char visual profile ('.' <1.0, 'o' 1.0-1.5, 'X' >1.5-2.5, '#' >2.5, 'f' repaired).
// Params: row - repaired readings; fixedR - repair flags. | Returns: 8-char picture string.
string pictureOf(double row[], bool fixedR[]) {
    string pic = "";
    for (int j = 0; j < NUM_READINGS; j++) {
        if (fixedR[j]) pic += 'f';
        else if (row[j] < RESTRICT_LEVEL) pic += '.';
        else if (row[j] <= HIGH_LEVEL) pic += 'o';
        else if (row[j] <= CLOSE_LEVEL) pic += 'X';
        else pic += '#';
    }
    return pic;
}

// [R5.7] Purpose: Finds highest real gas reading across all sections (earliest slot on tie) via pointer outputs.
// Params: gas 2D array, fixedR 2D array, slot, value, section output ptrs. | Returns: void.
void mostDangerous(double gas[][NUM_READINGS], bool fixedR[][NUM_READINGS], int *slot, double *value, int *section) {
    *slot = -1;
    for (int j = 0; j < NUM_READINGS; j++)
        for (int s = 0; s < NUM_SECTIONS; s++)
            if (!fixedR[s][j] && (*slot < 0 || gas[s][j] > *value)) {
                *slot = j; *value = gas[s][j]; *section = s;
            }
}

// [R5.1 - R5.4] Purpose: Reads 5x8 gas_log.txt into 2D array, repairs sensors, and stores fail counts & statuses.
// Params: gas, fixedR, fails, gasStat arrays. | Returns: true on success.
bool loadGas(double gas[][NUM_READINGS], bool fixedR[][NUM_READINGS], int fails[], int gasStat[]) {
    ifstream in(GAS_FILE.c_str());
    if (!in) { cout << GAS_FILE << " not found.\n"; return false; }
    for (int s = 0; s < NUM_SECTIONS; s++)
        for (int j = 0; j < NUM_READINGS; j++)
            if (!(in >> gas[s][j])) { cout << GAS_FILE << " has bad data.\n"; return false; }
    for (int s = 0; s < NUM_SECTIONS; s++) {
        fails[s] = repairSection(gas[s], fixedR[s]);
        gasStat[s] = gasStatusOf(gas[s], fails[s]);
    }
    return true;
}

// [R5.8] Purpose: Returns gas status of 1-based section number (used by Modules 8, 10, and 12).
// Params: sectionNo (1-5), gasStat array. | Returns: Gas status code.
int sectionStatus(int sectionNo, int gasStat[]) { return gasStat[sectionNo - 1]; }

// [R5.5 - R5.7] Purpose: Prints gas monitor table (min, max, avg, fails, status, picture) and most dangerous moment.
// Params: None. | Returns: void.
void showGasMonitor() {
    double gas[NUM_SECTIONS][NUM_READINGS], mn, mx, avg, value;
    bool fixedR[NUM_SECTIONS][NUM_READINGS];
    int fails[NUM_SECTIONS], gasStat[NUM_SECTIONS], depth[NUM_SECTIONS], tons[NUM_SECTIONS], score[NUM_SECTIONS], slot, sec;
    string sName[NUM_SECTIONS];
    if (!loadGas(gas, fixedR, fails, gasStat)) return;
    loadSections(sName, depth, tons, score);
    cout << fixed << setprecision(2) << left << setw(9) << "Section" << setw(7) << "Min" << setw(7) << "Max"
         << setw(7) << "Avg" << setw(8) << "Failed" << setw(13) << "Status" << "Picture\n";
    for (int s = 0; s < NUM_SECTIONS; s++) {
        sectionStats(gas[s], &mn, &mx, &avg);
        cout << setw(9) << s + 1 << setw(7) << mn << setw(7) << mx << setw(7) << avg << setw(8) << fails[s]
             << setw(13) << GAS_NAMES[sectionStatus(s + 1, gasStat)] << pictureOf(gas[s], fixedR[s]) << "\n";
    }
    mostDangerous(gas, fixedR, &slot, &value, &sec);
    if (slot >= 0)
        cout << "Most dangerous moment: " << setw(2) << right << setfill('0') << slot * HOURS_STEP << setfill(' ')
             << ":00, reading " << value << " in Section " << sec + 1 << " (" << sName[sec] << ").\n";
}

// ========================================
// Module 06: Worker Fitness Check (R6.1 - R6.5)
// ========================================
// [R6.1] Purpose: Converts DDMM date into day number (1-365) using MONTH_DAYS[] (non-leap year).
// Params: ddmm - 4-digit date. | Returns: Day of year.
int dayOfYear(string ddmm) {
    int day = (ddmm[0] - '0') * 10 + (ddmm[1] - '0');
    int mm = (ddmm[2] - '0') * 10 + (ddmm[3] - '0');
    for (int m = 0; m < mm - 1; m++) day += MONTH_DAYS[m];
    return day;
}

// [R6.1] Purpose: Computes elapsed days since medical check, adding 365 if medical date is later in year than today.
// Params: med, today - DDMM strings. | Returns: Days elapsed.
int daysSinceMedical(string med, string today) {
    int m = dayOfYear(med), t = dayOfYear(today);
    if (m > t) t += DAYS_IN_YEAR;
    return t - m;
}

// [R6.2] Purpose: Classifies fitness in order: >180d MEDICAL-DUE; >=48h REST; 151-180d MEDICAL-SOON; else FIT.
// Params: hours, med, today. | Returns: Fitness status code.
int fitnessOf(int hours, string med, string today) {
    int days = daysSinceMedical(med, today);
    if (days > MED_DUE_DAYS) return FIT_DUE;
    if (hours >= REST_HOURS) return FIT_REST;
    if (days >= MED_SOON_FROM) return FIT_SOON;
    return FIT_OK;
}

// [R6.3] Purpose: Returns true for ELIGIBLE statuses (FIT, MEDICAL-SOON) and false for BLOCKED (MEDICAL-DUE, REST).
// Params: status - fitness code. | Returns: Eligibility bool.
bool isEligible(int status) { return status == FIT_OK || status == FIT_SOON; }

// [R6.4, R6.5] Purpose: Prints all workers' fitness table and per-skill eligible/blocked summary for active shift.
// Params: today, shift, worker arrays, count. | Returns: void.
void showFitness(string today, char shift, string *tags, string *names, int *hours, string *meds, int count) {
    int elig[NUM_SKILLS] = {0}, blocked[NUM_SKILLS] = {0};
    cout << left << setw(15) << "Tag" << setw(18) << "Name" << setw(6) << "Days" << setw(7) << "Hours" << setw(14) << "Status" << "Decision\n";
    for (int i = 0; i < count; i++) {
        int st = fitnessOf(hours[i], meds[i], today);
        cout << setw(15) << tags[i] << setw(18) << displayName(names[i]) << setw(6) << daysSinceMedical(meds[i], today)
             << setw(7) << hours[i] << setw(14) << FIT_NAMES[st] << (isEligible(st) ? "ELIGIBLE" : "BLOCKED") << "\n";
        if (tagShift(tags[i]) != shift) continue;
        if (isEligible(st)) elig[tagSkill(tags[i]) - 1]++;
        else blocked[tagSkill(tags[i]) - 1]++;
    }
    cout << "\nShift " << shift << "\n" << setw(10) << "Skill" << setw(10) << "Eligible" << "Blocked\n";
    for (int k = 0; k < NUM_SKILLS; k++)
        cout << setw(10) << SKILL_NAMES[k] << setw(10) << elig[k] << blocked[k] << "\n";
}

// ========================================
// Module 07: Section Registry and Crew Demand (R7.1 - R7.5)
// ========================================
// [R7.1, R7.2] Purpose: Reads sections.txt and computes priority score = (depth/100)*3 + tons/20 (integer division).
// Params: sName, depth, tons, score arrays. | Returns: true on success.
bool loadSections(string sName[], int depth[], int tons[], int score[]) {
    ifstream in(SECTIONS_FILE.c_str());
    if (!in) { cout << SECTIONS_FILE << " not found.\n"; return false; }
    for (int s = 0; s < NUM_SECTIONS; s++) {
        int idx; string name;
        if (!(in >> idx >> name) || idx < 1 || idx > NUM_SECTIONS || !(in >> depth[idx - 1] >> tons[idx - 1])) {
            cout << SECTIONS_FILE << " has bad data.\n";
            return false;
        }
        sName[idx - 1] = name;
    }
    for (int s = 0; s < NUM_SECTIONS; s++)
        score[s] = (depth[s] / DEPTH_DIV) * DEPTH_WEIGHT + tons[s] / TONNE_DIV;
    return true;
}

// [R7.2] Purpose: Sorts section indexes via pointer arithmetic by highest score first (deeper section breaks ties).
// Params: score, depth arrays; order pointer. | Returns: void.
void sortPriority(int score[], int depth[], int *order) {
    for (int s = 0; s < NUM_SECTIONS; s++) *(order + s) = s;
    for (int a = 0; a < NUM_SECTIONS - 1; a++)
        for (int b = 0; b < NUM_SECTIONS - 1 - a; b++) {
            int x = *(order + b), y = *(order + b + 1);
            if (score[y] > score[x] || (score[y] == score[x] && depth[y] > depth[x])) {
                *(order + b) = y; *(order + b + 1) = x;
            }
        }
}

// [R7.3, R7.4] Purpose: Reads crew_requests.txt into 2D demand[section][skill] array, summing repeated requests.
// Params: demand 2D array. | Returns: true on success.
bool loadRequests(int demand[][NUM_SKILLS]) {
    for (int s = 0; s < NUM_SECTIONS; s++)
        for (int k = 0; k < NUM_SKILLS; k++) demand[s][k] = 0;
    ifstream in(REQUESTS_FILE.c_str());
    if (!in) { cout << REQUESTS_FILE << " not found.\n"; return false; }
    int s, k, c;
    for (int n = 0; n < MAX_REQUEST_LINES && in >> s >> k >> c; n++)
        if (s >= 1 && s <= NUM_SECTIONS && k >= 1 && k <= NUM_SKILLS) demand[s - 1][k - 1] += c;
    return true;
}

// [R7.5] Purpose: Displays sections in priority order and 2D crew demand table with row, column, and grand totals.
// Params: None. | Returns: void.
void showSections() {
    string sName[NUM_SECTIONS];
    int depth[NUM_SECTIONS], tons[NUM_SECTIONS], score[NUM_SECTIONS], order[NUM_SECTIONS], demand[NUM_SECTIONS][NUM_SKILLS];
    int colTotal[NUM_SKILLS] = {0}, grand = 0;
    if (!loadSections(sName, depth, tons, score) || !loadRequests(demand)) return;
    sortPriority(score, depth, order);
    cout << "Priority order:\n";
    for (int p = 0; p < NUM_SECTIONS; p++)
        cout << "  " << p + 1 << ". " << left << setw(15) << sName[order[p]] << "score " << score[order[p]] << "\n";
    cout << "\n" << setw(15) << "Section";
    for (int k = 0; k < NUM_SKILLS; k++) cout << setw(9) << SKILL_NAMES[k];
    cout << "Total\n";
    for (int s = 0; s < NUM_SECTIONS; s++) {
        int row = 0;
        cout << setw(15) << sName[s];
        for (int k = 0; k < NUM_SKILLS; k++) {
            cout << setw(9) << demand[s][k];
            row += demand[s][k]; colTotal[k] += demand[s][k];
        }
        cout << row << "\n";
        grand += row;
    }
    cout << setw(15) << "Total";
    for (int k = 0; k < NUM_SKILLS; k++) cout << setw(9) << colTotal[k];
    cout << grand << "\n";
}

// ========================================
// Module 10: Escape Route Planner (R10.1 - R10.6)
// ========================================
// [R10.1] Purpose: Loads 6x6 tunnel distance matrix (junction 0 = EXIT, 1-5 = sections) from tunnels.txt.
// Params: tun 2D matrix. | Returns: true on success.
bool loadTunnels(int tun[][NUM_JUNCTIONS]) {
    ifstream in(TUNNELS_FILE.c_str());
    if (!in) { cout << TUNNELS_FILE << " not found.\n"; return false; }
    for (int a = 0; a < NUM_JUNCTIONS; a++)
        for (int b = 0; b < NUM_JUNCTIONS; b++)
            if (!(in >> tun[a][b])) { cout << TUNNELS_FILE << " has bad data.\n"; return false; }
    return true;
}

// [R10.2, R10.3, R10.4] Purpose: Mandatory Recursive Function #3 - DFS backtracking to EXIT avoiding CLOSED/SENSOR-FAIL sections.
// Params: tun, gasStat, cur, visited, path, len, dist, count/best/bestLen/bestDist/bestTime ptrs. | Returns: void.
void escapeR(int tun[][NUM_JUNCTIONS], int gasStat[], int cur, bool visited[], int path[], int len, int dist, int *count, int best[], int *bestLen, int *bestDist, double *bestTime) {
    if (cur == EXIT_JUNCTION) {
        double time = dist / WALK_SPEED + JUNCTION_MINUTES * (len - 2); (*count)++;
        if (*bestLen == 0 || time < *bestTime || (time == *bestTime && dist < *bestDist)) {
            for (int i = 0; i < len; i++) best[i] = path[i];
            *bestLen = len; *bestDist = dist; *bestTime = time;
        }
        return;
    }
    for (int next = 0; next < NUM_JUNCTIONS; next++) {
        if (tun[cur][next] <= 0 || visited[next]) continue;
        if (next != EXIT_JUNCTION && sectionStatus(next, gasStat) >= GAS_CLOSED) continue;
        visited[next] = true; path[len] = next;
        escapeR(tun, gasStat, next, visited, path, len + 1, dist + tun[cur][next], count, best, bestLen, bestDist, bestTime);
        visited[next] = false;
    }
}

// [R10.2, R10.5] Purpose: Plans escapes for all OPEN/RESTRICTED sections and sets NO-ESCAPE / LONG-ESCAPE flags.
// Params: tun, gasStat, ePath, eLen, eDist, eCount, eFlag, eTime. | Returns: void.
void planEscapes(int tun[][NUM_JUNCTIONS], int gasStat[], int ePath[][NUM_JUNCTIONS], int eLen[], int eDist[], int eCount[], int eFlag[], double eTime[]) {
    for (int s = 0; s < NUM_SECTIONS; s++) {
        eLen[s] = eDist[s] = eCount[s] = 0; eTime[s] = 0;
        if (gasStat[s] >= GAS_CLOSED) { eFlag[s] = ESC_SKIP; continue; }
        bool visited[NUM_JUNCTIONS] = {false};
        int path[NUM_JUNCTIONS]; visited[s + 1] = true; path[0] = s + 1;
        escapeR(tun, gasStat, s + 1, visited, path, 1, 0, &eCount[s], ePath[s], &eLen[s], &eDist[s], &eTime[s]);
        if (eCount[s] == 0) eFlag[s] = ESC_NONE;
        else if (eTime[s] > ESCAPE_LIMIT) eFlag[s] = ESC_LONG;
        else eFlag[s] = ESC_OK;
    }
}

// [R10.6] Purpose: Prints best path by name (-> EXIT), metres, minutes (2 decimals), path count, and flags.
// Params: out stream, date, sName, gasStat, escape result arrays. | Returns: void.
void printEscapes(ostream &out, string date, string sName[], int gasStat[], int ePath[][NUM_JUNCTIONS], int eLen[], int eDist[], int eCount[], int eFlag[], double eTime[]) {
    out << "ESCAPE ROUTES " << date << "\n" << fixed << setprecision(2);
    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (eFlag[s] == ESC_SKIP) continue;
        out << sName[s] << " (" << GAS_NAMES[gasStat[s]] << "): ";
        if (eFlag[s] == ESC_NONE) { out << "NO-ESCAPE\n"; continue; }
        for (int i = 0; i < eLen[s]; i++)
            out << (i > 0 ? " -> " : "") << (ePath[s][i] == EXIT_JUNCTION ? "EXIT" : sName[ePath[s][i] - 1]);
        out << ", " << eDist[s] << " m, " << eTime[s] << " minutes, " << eCount[s] << " path(s)"
            << (eFlag[s] == ESC_LONG ? ", LONG-ESCAPE" : "") << "\n";
    }
}

// [R10.6] Purpose: Loads sections, gas, requests, and tunnels, sorts priority, plans escapes, and optionally writes escape_DDMM.txt.
// Params: mine arrays, date, show flag. | Returns: true if all 4 files loaded.
bool loadMine(string sName[], int depth[], int gasStat[], int order[], int demand[][NUM_SKILLS], int eFlag[], double eTime[], string date, bool show) {
    double gas[NUM_SECTIONS][NUM_READINGS]; bool fixedR[NUM_SECTIONS][NUM_READINGS];
    int fails[NUM_SECTIONS], tons[NUM_SECTIONS], score[NUM_SECTIONS], tun[NUM_JUNCTIONS][NUM_JUNCTIONS];
    int ePath[NUM_SECTIONS][NUM_JUNCTIONS], eLen[NUM_SECTIONS], eDist[NUM_SECTIONS], eCount[NUM_SECTIONS];
    if (!loadSections(sName, depth, tons, score) || !loadGas(gas, fixedR, fails, gasStat) || !loadRequests(demand) || !loadTunnels(tun))
        return false;
    sortPriority(score, depth, order);
    planEscapes(tun, gasStat, ePath, eLen, eDist, eCount, eFlag, eTime);
    if (!show) return true;
    string file = "escape_" + date + ".txt"; ofstream out(file.c_str());
    printEscapes(cout, date, sName, gasStat, ePath, eLen, eDist, eCount, eFlag, eTime);
    printEscapes(out, date, sName, gasStat, ePath, eLen, eDist, eCount, eFlag, eTime);
    return true;
}

// [R10.6] Purpose: Computes escape routes, prints to screen, and writes escape_DDMM.txt.
// Params: date - DDMM string. | Returns: void.
void showEscapes(string date) {
    string sName[NUM_SECTIONS]; int depth[NUM_SECTIONS], gasStat[NUM_SECTIONS], order[NUM_SECTIONS], eFlag[NUM_SECTIONS];
    int demand[NUM_SECTIONS][NUM_SKILLS]; double eTime[NUM_SECTIONS];
    loadMine(sName, depth, gasStat, order, demand, eFlag, eTime, date, true);
}

// ========================================
// Module 08: Crew Assignment Engine (R8.1 - R8.9)
// ========================================
// [R8.3, R8.7] Purpose: Picks best free worker for skill (most=true: highest hours/emp for standby; most=false: fewest hours/emp for crew).
// Params: tags, hours, count, state ptr, skill (1-5), most flag. | Returns: Worker index or -1.
int pickWorker(string *tags, int *hours, int count, int *state, int skill, bool most) {
    int best = -1;
    for (int i = 0; i < count; i++) {
        if (*(state + i) != W_FREE || tagSkill(tags[i]) != skill) continue;
        if (best < 0) { best = i; continue; }
        bool better;
        if (most) better = hours[i] > hours[best] || (hours[i] == hours[best] && tagEmp(tags[i]) > tagEmp(tags[best]));
        else better = hours[i] < hours[best] || (hours[i] == hours[best] && tagEmp(tags[i]) < tagEmp(tags[best]));
        if (better) best = i;
    }
    return best;
}

// [R8.4] Purpose: Checks if section is skipped (CLOSED, SENSOR-FAIL, NO-ESCAPE, LONG-ESCAPE, or NO-FOREMAN).
// Params: s, gasStat, eFlag, demand. | Returns: Crew status code.
int skipReason(int s, int gasStat[], int eFlag[], int demand[][NUM_SKILLS]) {
    if (gasStat[s] == GAS_CLOSED) return CS_CLOSED;
    if (gasStat[s] == GAS_SENSOR) return CS_SENSOR;
    if (eFlag[s] == ESC_NONE) return CS_NOESC;
    if (eFlag[s] == ESC_LONG) return CS_LONGESC;
    if (demand[s][FOREMAN - 1] == 0) return CS_NOFOREMAN;
    return CS_STAFFED;
}

// [R8.4 - R8.8] Purpose: Staffs section skill 5 down to 1, enforces RESTRICTED cap (4), labels FULL/CAPPED/SHORT/NONE, cancels if Foreman unmet.
// Params: s, gasStat, eFlag, demand, worker arrays, state ptr, given/reqStat/crewStat/crewTotal. | Returns: void.
void staffSection(int s, int gasStat[], int eFlag[], int demand[][NUM_SKILLS], string *tags, int *hours, int count, int *state, int given[][NUM_SKILLS], int reqStat[][NUM_SKILLS], int crewStat[], int crewTotal[]) {
    for (int k = 0; k < NUM_SKILLS; k++) { given[s][k] = 0; reqStat[s][k] = RQ_NONE; }
    crewTotal[s] = 0; crewStat[s] = skipReason(s, gasStat, eFlag, demand);
    if (crewStat[s] != CS_STAFFED) return;
    for (int k = NUM_SKILLS - 1; k >= 0; k--) {
        bool capped = false;
        while (given[s][k] < demand[s][k]) {
            int w = pickWorker(tags, hours, count, state, k + 1, false);
            if (w < 0) break;
            if (gasStat[s] == GAS_RESTRICTED && crewTotal[s] >= RESTRICTED_CAP) { capped = true; break; }
            *(state + w) = s + 1; given[s][k]++; crewTotal[s]++;
        }
        if (given[s][k] == demand[s][k]) reqStat[s][k] = RQ_FULL;
        else if (capped) reqStat[s][k] = RQ_CAPPED;
        else if (given[s][k] > 0) reqStat[s][k] = RQ_SHORT;
        if (k == FOREMAN - 1 && given[s][k] < demand[s][k]) {
            for (int i = 0; i < count; i++)
                if (*(state + i) == s + 1) *(state + i) = W_FREE;
            for (int j = 0; j < NUM_SKILLS; j++) { given[s][j] = 0; reqStat[s][j] = RQ_NONE; }
            crewTotal[s] = 0; crewStat[s] = CS_CANCELLED;
            return;
        }
    }
}

// [R8.9] Purpose: Outputs rescue standby list and full per-section crew assignment details.
// Params: out stream, date, shift, mine/crew/worker arrays, state, standby. | Returns: void.
void printCrew(ostream &out, string date, char shift, string sName[], int order[], int demand[][NUM_SKILLS], int given[][NUM_SKILLS], int reqStat[][NUM_SKILLS], int crewStat[], int crewTotal[], string *tags, string *names, int count, int *state, int standby[]) {
    out << "CREW ASSIGNMENT " << date << " Shift " << shift << "\nStandby:\n";
    for (int k = 0; k < NUM_SKILLS; k++)
        out << "  " << left << setw(9) << SKILL_NAMES[k] << (standby[k] < 0 ? "none" : displayName(names[standby[k]])) << "\n";
    for (int p = 0; p < NUM_SECTIONS; p++) {
        int s = order[p];
        out << sName[s] << ": " << CREW_NAMES[crewStat[s]] << ", " << crewTotal[s] << " worker(s)\n";
        for (int k = NUM_SKILLS - 1; k >= 0; k--) {
            if (demand[s][k] == 0) continue;
            out << "  " << setw(9) << SKILL_NAMES[k] << "asked " << demand[s][k] << "  given " << given[s][k]
                << "  " << setw(8) << RQ_NAMES[reqStat[s][k]];
            for (int i = 0; i < count; i++)
                if (*(state + i) == s + 1 && tagSkill(tags[i]) == k + 1) out << displayName(names[i]) << "  ";
            out << "\n";
        }
    }
}

// [R12.2] Purpose: Categorizes current shift workers by skill into Assigned, Standby, Eligible unused, and Blocked.
// Params: shift, tags, names, count, state ptr, partNames, partCnt. | Returns: void.
void buildPart1(char shift, string *tags, string *names, int count, int *state, string partNames[][PART1_COLS], int partCnt[][PART1_COLS]) {
    for (int k = 0; k < NUM_SKILLS; k++)
        for (int c = 0; c < PART1_COLS; c++) { partNames[k][c] = ""; partCnt[k][c] = 0; }
    for (int i = 0; i < count; i++) {
        if (tagShift(tags[i]) != shift) continue;
        int st = *(state + i), col = 3;
        if (st > 0) col = 0;
        else if (st == W_STANDBY) col = 1;
        else if (st == W_FREE) col = 2;
        int k = tagSkill(tags[i]) - 1;
        partNames[k][col] += displayName(names[i]) + "  "; partCnt[k][col]++;
    }
}

// [R8.1 - R8.9] Purpose: Single-run guard (R8.1), standby (R8.3), priority staffing (R8.4-R8.8), writes crew_DDMM_S.txt and logs ASSIGN.
// Params: user, date, shift, worker arrays, count, output crew/report arrays. | Returns: true if newly assigned.
bool assignCrews(string user, string date, char shift, string *tags, string *names, int *hours, string *meds, int count, int given[][NUM_SKILLS], int crewStat[], int crewTotal[], string partNames[][PART1_COLS], int partCnt[][PART1_COLS]) {
    string file = "crew_" + date + "_" + shift + ".txt";
    ifstream check(file.c_str());
    if (check) { cout << "Already assigned. Showing " << file << ":\n"; showFile(file); return false; }
    string sName[NUM_SECTIONS];
    int depth[NUM_SECTIONS], gasStat[NUM_SECTIONS], order[NUM_SECTIONS], demand[NUM_SECTIONS][NUM_SKILLS], eFlag[NUM_SECTIONS];
    int reqStat[NUM_SECTIONS][NUM_SKILLS], standby[NUM_SKILLS]; double eTime[NUM_SECTIONS];
    if (!loadMine(sName, depth, gasStat, order, demand, eFlag, eTime, date, false)) return false;
    int *state = new int[count];
    for (int i = 0; i < count; i++) {
        if (tagShift(tags[i]) != shift) state[i] = W_OTHER;
        else if (!isEligible(fitnessOf(hours[i], meds[i], date))) state[i] = W_BLOCKED;
        else state[i] = W_FREE;
    }
    for (int k = 0; k < NUM_SKILLS; k++) {
        standby[k] = pickWorker(tags, hours, count, state, k + 1, true);
        if (standby[k] >= 0) state[standby[k]] = W_STANDBY;
    }
    for (int p = 0; p < NUM_SECTIONS; p++)
        staffSection(order[p], gasStat, eFlag, demand, tags, hours, count, state, given, reqStat, crewStat, crewTotal);
    ofstream out(file.c_str());
    printCrew(cout, date, shift, sName, order, demand, given, reqStat, crewStat, crewTotal, tags, names, count, state, standby);
    printCrew(out, date, shift, sName, order, demand, given, reqStat, crewStat, crewTotal, tags, names, count, state, standby);
    buildPart1(shift, tags, names, count, state, partNames, partCnt); delete[] state;
    writeLog(date, user + " > ASSIGN > " + file);
    return true;
}

// ========================================
// Module 09: Oxygen Cylinder Planner (R9.1 - R9.6)
// ========================================
// [R9.3, R9.4] Purpose: Mandatory Recursive Function #2 - finds minimum-cylinder, then minimum-extra oxygen combination (no greedy).
// Params: need, type, counts, used, total, best, fewest ptr, bestExtra ptr. | Returns: void.
void oxyPack(int need, int type, int counts[], int used, int total, int best[], int *fewest, int *bestExtra) {
    if (used > *fewest) return;
    if (type == NUM_CYL) {
        if (total < need) return;
        if (used < *fewest || (used == *fewest && total - need < *bestExtra)) {
            *fewest = used; *bestExtra = total - need;
            for (int t = 0; t < NUM_CYL; t++) best[t] = counts[t];
        }
        return;
    }
    int remaining = need > total ? need - total : 0;
    int maxCount = (remaining + CYL_MINUTES[type] - 1) / CYL_MINUTES[type];
    for (int c = 0; c <= maxCount; c++) {
        counts[type] = c;
        oxyPack(need, type + 1, counts, used + c, total + c * CYL_MINUTES[type], best, fewest, bestExtra);
    }
    counts[type] = 0;
}

// [R9.3, R9.4] Purpose: Initializes bounds and calls recursive oxyPack() for required oxygen minutes.
// Params: need, best array, cylinders ptr, extra ptr. | Returns: void.
void bestCylinders(int need, int best[], int *cylinders, int *extra) {
    int counts[NUM_CYL] = {0};
    *cylinders = *extra = NO_ANSWER; oxyPack(need, 0, counts, 0, 0, best, cylinders, extra);
}

// [R9.2, R9.5] Purpose: Calculates (30 + depth/20) * workers and prints optimal cylinders + extra for each staffed section.
// Params: assigned flag, crewStat, crewTotal. | Returns: void.
void oxygenPlan(bool assigned, int crewStat[], int crewTotal[]) {
    if (!assigned) { cout << "Assign crews first.\n"; return; }
    string sName[NUM_SECTIONS];
    int depth[NUM_SECTIONS], tons[NUM_SECTIONS], score[NUM_SECTIONS], best[NUM_CYL], cyl, extra;
    if (!loadSections(sName, depth, tons, score)) return;
    cout << left << setw(15) << "Section" << setw(9) << "Minutes" << setw(8) << "Large" << setw(8) << "Medium" << setw(8) << "Small" << "Extra\n";
    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (crewStat[s] != CS_STAFFED) continue;
        int need = (OXY_BASE + depth[s] / OXY_DEPTH_DIV) * crewTotal[s];
        bestCylinders(need, best, &cyl, &extra);
        cout << setw(15) << sName[s] << setw(9) << need << setw(8) << best[0] << setw(8) << best[1] << setw(8) << best[2] << extra << "\n";
    }
}

// [R9.6] Purpose: Interactive menu calculator displaying optimal cylinders and extra minutes for user-entered minutes.
// Params: None. | Returns: void.
void cylinderCalculator() {
    int need, best[NUM_CYL], cyl, extra;
    if (!readInt("Minutes needed: ", need)) return;
    bestCylinders(need, best, &cyl, &extra);
    for (int t = 0; t < NUM_CYL; t++)
        if (best[t] > 0) cout << best[t] << " " << CYL_NAMES[t] << "  ";
    cout << "Extra minutes: " << extra << "\n";
}

// ========================================
// Module 11: Shift Log and Undo (R11.1 - R11.5)
// ========================================
// [R11.1, R11.3] Purpose: Queues pre-date login events in memory until session date is entered.
// Params: pend array, pendCount ptr, user, action, details. | Returns: void.
void addPending(string pend[], int *pendCount, string user, string action, string details) {
    if (*pendCount >= MAX_PENDING) return;
    pend[*pendCount] = user + " > " + action + " > " + details; (*pendCount)++;
}

// [R11.2] Purpose: Reads the last non-empty line of mine_log.txt (or returns '0000' if empty).
// Params: None. | Returns: Last log line string.
string lastLogLine() {
    ifstream in(LOG_FILE.c_str());
    string line, last = "0000";
    while (getline(in, line))
        if (trimStr(line) != "") last = trimStr(line);
    return last;
}

// [R11.1, R11.2, R11.3] Purpose: Continues serial on same date or restarts at 0001 on new date, appending to mine_log.txt.
// Params: date - DDMM; body - 'user > ACTION > details'. | Returns: void.
void writeLog(string date, string body) {
    string last = lastLogLine(); int serial = 0;
    if ((int)last.size() < DATE_LEN + 1 + SERIAL_DIGITS || last.substr(0, DATE_LEN) != date || !toInt(last.substr(DATE_LEN + 1, SERIAL_DIGITS), serial)) serial = 0;
    string num = to_string(serial + 1);
    while ((int)num.size() < SERIAL_DIGITS) num = "0" + num;
    ofstream out(LOG_FILE.c_str(), ios::app);
    out << date << "-" << num << " > " << body << "\n";
}

// [R11.1] Purpose: Writes all buffered pre-login events to mine_log.txt once date is known.
// Params: pend array, pendCount ptr, date. | Returns: void.
void flushPending(string pend[], int *pendCount, string date) {
    for (int i = 0; i < *pendCount; i++) writeLog(date, pend[i]);
    *pendCount = 0;
}

// [R11.4] Purpose: Saves up to 3 recent worker changes (ADD/EDIT/DELETE) with author username.
// Params: undoRec 2D stack, undoCount ptr, type, user, tag, name, hours, med, pos. | Returns: void.
void pushUndo(string undoRec[][UNDO_FIELDS], int *undoCount, string type, string user, string tag, string name, int hours, string med, int pos) {
    if (*undoCount == UNDO_MAX) {
        for (int r = 1; r < UNDO_MAX; r++)
            for (int f = 0; f < UNDO_FIELDS; f++) undoRec[r - 1][f] = undoRec[r][f];
        (*undoCount)--;
    }
    string rec[UNDO_FIELDS] = {type, user, tag, name, to_string(hours), med, to_string(pos)};
    for (int f = 0; f < UNDO_FIELDS; f++) undoRec[*undoCount][f] = rec[f];
    (*undoCount)++;
}

// [R11.4] Purpose: Reverses newest worker change ONLY if owned by current user, saves workers.txt, logs UNDO.
// Params: user, date, worker array refs, count ref, undoRec, undoCount ptr. | Returns: void.
void undoChange(string user, string date, string *&tags, string *&names, int *&hours, string *&meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount) {
    if (*undoCount == 0) { cout << "Nothing to undo.\n"; return; }
    string *r = undoRec[*undoCount - 1];
    if (r[U_USER] != user) { cout << "Refused: the newest change belongs to " << r[U_USER] << ".\n"; return; }
    int h, pos, i = findWorker(tags, count, r[U_TAG]);
    toInt(r[U_HOURS], h); toInt(r[U_POS], pos);
    if (r[U_TYPE] == "DELETE") insertWorkerAt(tags, names, hours, meds, count, pos, r[U_TAG], r[U_NAME], h, r[U_MED]);
    else if (r[U_TYPE] == "ADD" && i >= 0) removeWorkerAt(tags, names, hours, meds, count, i);
    else if (i >= 0) { hours[i] = h; meds[i] = r[U_MED]; }
    saveWorkers(tags, names, hours, meds, count);
    writeLog(date, user + " > UNDO > " + r[U_TYPE] + " " + r[U_TAG]);
    cout << "Undone: " << r[U_TYPE] << " of " << displayName(r[U_NAME]) << ".\n";
    (*undoCount)--;
}

// [R11.5] Purpose: Safety Officer only: shows last 10 lines of mine_log.txt, newest first, via circular buffer.
// Params: None. | Returns: void.
void showLog() {
    ifstream in(LOG_FILE.c_str());
    string ring[LOG_VIEW_LINES], line; int total = 0;
    while (getline(in, line))
        if (trimStr(line) != "") ring[total++ % LOG_VIEW_LINES] = line;
    for (int i = 0; i < total && i < LOG_VIEW_LINES; i++) cout << ring[(total - 1 - i) % LOG_VIEW_LINES] << "\n";
}

// ========================================
// Module 12: Shift Report and Rankings (R12.1 - R12.7)
// ========================================
// [R12.4, R12.7] Purpose: Sorts section index array via pointers by fill rate descending (deeper on tie); original arrays unchanged.
// Params: idx ptr, m, rate array, depth array. | Returns: void.
void sortByFill(int *idx, int m, double rate[], int depth[]) {
    for (int a = 0; a < m - 1; a++)
        for (int b = 0; b < m - 1 - a; b++) {
            int x = *(idx + b), y = *(idx + b + 1);
            if (rate[y] > rate[x] || (rate[y] == rate[x] && depth[y] > depth[x])) {
                *(idx + b) = y; *(idx + b + 1) = x;
            }
        }
}

// [R12.6, R12.7] Purpose: Sorts worker index array via pointers by weekly hours descending (lower emp on tie); original arrays unchanged.
// Params: idx ptr, m, tags, hours. | Returns: void.
void sortByHours(int *idx, int m, string *tags, int *hours) {
    for (int a = 0; a < m - 1; a++)
        for (int b = 0; b < m - 1 - a; b++) {
            int x = *(idx + b), y = *(idx + b + 1);
            if (hours[y] > hours[x] || (hours[y] == hours[x] && tagEmp(tags[y]) < tagEmp(tags[x]))) {
                *(idx + b) = y; *(idx + b + 1) = x;
            }
        }
}

// [R12.1 - R12.7] Purpose: Formats and prints all 5 parts of shift report using non-destructive pointer-sorted rankings.
// Params: out stream, date, shift, mine/crew/worker arrays, count. | Returns: void.
void printReport(ostream &out, string date, char shift, string sName[], int depth[], int gasStat[], int eFlag[], double eTime[], int demand[][NUM_SKILLS], int given[][NUM_SKILLS], int crewStat[], int crewTotal[], string partNames[][PART1_COLS], int partCnt[][PART1_COLS], string *tags, string *names, int *hours, int count) {
    int idx[NUM_SECTIONS], asked[NUM_SECTIONS], got[NUM_SECTIONS], cyl[NUM_CYL] = {0}, best[NUM_CYL], n, extra, m = 0;
    double rate[NUM_SECTIONS];
    out << "SHIFT REPORT " << date << " Shift " << shift << "\n\nPART 1\n" << fixed << setprecision(2);
    for (int k = 0; k < NUM_SKILLS; k++)
        for (int c = 0; c < PART1_COLS; c++)
            out << left << setw(9) << SKILL_NAMES[k] << setw(17) << PART1_NAMES[c] << setw(3) << partCnt[k][c] << partNames[k][c] << "\n";
    out << "\nPART 2\n";
    for (int s = 0; s < NUM_SECTIONS; s++) {
        out << setw(15) << sName[s] << setw(13) << GAS_NAMES[gasStat[s]] << setw(14) << CREW_NAMES[crewStat[s]];
        if (eFlag[s] == ESC_OK || eFlag[s] == ESC_LONG) out << eTime[s] << "\n";
        else out << "-\n";
    }
    for (int s = 0; s < NUM_SECTIONS; s++) {
        asked[s] = got[s] = 0;
        for (int k = 0; k < NUM_SKILLS; k++) { asked[s] += demand[s][k]; got[s] += given[s][k]; }
        rate[s] = asked[s] > 0 ? 100.0 * got[s] / asked[s] : 0;
        if (asked[s] > 0) idx[m++] = s;
    }
    sortByFill(idx, m, rate, depth);
    out << "\nPART 3\n";
    for (int i = 0; i < m; i++) out << setw(15) << sName[idx[i]] << rate[idx[i]] << "%\n";
    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (crewStat[s] != CS_STAFFED) continue;
        bestCylinders((OXY_BASE + depth[s] / OXY_DEPTH_DIV) * crewTotal[s], best, &n, &extra);
        for (int t = 0; t < NUM_CYL; t++) cyl[t] += best[t];
    }
    out << "\nPART 4\n";
    for (int t = 0; t < NUM_CYL; t++) out << setw(8) << CYL_NAMES[t] << cyl[t] << "\n";
    int *rank = new int[count + 1], r = 0;
    for (int i = 0; i < count; i++)
        if (tagShift(tags[i]) == shift) rank[r++] = i;
    sortByHours(rank, r, tags, hours);
    out << "\nPART 5\n";
    for (int i = 0; i < r; i++) out << setw(15) << tags[rank[i]] << setw(18) << displayName(names[rank[i]]) << hours[rank[i]] << "\n";
    delete[] rank;
}

// [R12.1] Purpose: Writes shift_report_DDMM_S.txt, displays on screen, and logs REPORT.
// Params: user, date, shift, worker arrays, count, assigned flag, crew/part1 arrays. | Returns: void.
void generateReport(string user, string date, char shift, string *tags, string *names, int *hours, int count, bool assigned, int given[][NUM_SKILLS], int crewStat[], int crewTotal[], string partNames[][PART1_COLS], int partCnt[][PART1_COLS]) {
    if (!assigned) { cout << "Assign crews first.\n"; return; }
    string sName[NUM_SECTIONS];
    int depth[NUM_SECTIONS], gasStat[NUM_SECTIONS], order[NUM_SECTIONS], demand[NUM_SECTIONS][NUM_SKILLS], eFlag[NUM_SECTIONS];
    double eTime[NUM_SECTIONS];
    if (!loadMine(sName, depth, gasStat, order, demand, eFlag, eTime, date, false)) return;
    string file = "shift_report_" + date + "_" + shift + ".txt"; ofstream out(file.c_str());
    printReport(cout, date, shift, sName, depth, gasStat, eFlag, eTime, demand, given, crewStat, crewTotal, partNames, partCnt, tags, names, hours, count);
    printReport(out, date, shift, sName, depth, gasStat, eFlag, eTime, demand, given, crewStat, crewTotal, partNames, partCnt, tags, names, hours, count);
    writeLog(date, user + " > REPORT > " + file);
}

// ========================================
// Main Menu Integration (I.1 - I.4)
// ========================================
// [I.1, R1.7] Purpose: Checks if user's role permits accessing the given menu option.
// Params: role ('O','S','G'), option (1-22). | Returns: true if permitted.
bool allowed(char role, int option) { return option >= 1 && option <= MENU_COUNT && MENU_ROLES[option - 1].find(role) != string::npos; }

// [I.1] Purpose: Displays only the menu options allowed for the user's role, plus 0. Logout.
// Params: role. | Returns: void.
void showMenu(char role) {
    cout << "\n----- MAIN MENU -----\n";
    for (int i = 1; i <= MENU_COUNT; i++)
        if (allowed(role, i)) cout << i << ". " << MENU_TEXT[i - 1] << "\n";
    cout << "0. Logout\n";
}

// [I.1 - I.4] Purpose: Runs one authenticated shift session: date/shift, flush logs, load workers, and role-checked menu loop.
// Params: user, role, user arrays, pend buffer, worker array refs, count ref, undo stack. | Returns: void.
void runSession(string user, char role, string uName[], string uPass[], char uRole[], int uFail[], int *uCount, string pend[], int *pendCount, string *&tags, string *&names, int *&hours, string *&meds, int &count, string undoRec[][UNDO_FIELDS], int *undoCount) {
    string date; char shift;
    if (!askDate(&date) || !askShift(&shift)) return;
    flushPending(pend, pendCount, date);
    if (tags == nullptr) loadWorkers(tags, names, hours, meds, count);
    bool assigned = false;
    int given[NUM_SECTIONS][NUM_SKILLS], crewStat[NUM_SECTIONS], crewTotal[NUM_SECTIONS], partCnt[NUM_SKILLS][PART1_COLS], c;
    string partNames[NUM_SKILLS][PART1_COLS];
    while (true) {
        showMenu(role);
        if (!readInt("Choice: ", c)) { if (cin.eof()) return; continue; }
        if (c == 0) return;
        if (!allowed(role, c)) { cout << "Not allowed.\n"; continue; }
        switch (c) {
            case 1: loadWorkers(tags, names, hours, meds, count); break;
            case 2: showWorkers(tags, names, hours, meds, count); break;
            case 3: decodeTagMenu(); break;
            case 4: searchMenu(date, tags, names, hours, meds, count); break;
            case 5: addWorker(user, date, tags, names, hours, meds, count, undoRec, undoCount); break;
            case 6: editWorker(0, user, date, tags, names, hours, meds, count, undoRec, undoCount); break;
            case 7: editWorker(1, user, date, tags, names, hours, meds, count, undoRec, undoCount); break;
            case 8: deleteWorker(user, date, tags, names, hours, meds, count, undoRec, undoCount); break;
            case 9: undoChange(user, date, tags, names, hours, meds, count, undoRec, undoCount); break;
            case 10: showGasMonitor(); break;
            case 11: showFitness(date, shift, tags, names, hours, meds, count); break;
            case 12: showSections(); break;
            case 13: showEscapes(date); break;
            case 14: if (assignCrews(user, date, shift, tags, names, hours, meds, count, given, crewStat, crewTotal, partNames, partCnt)) assigned = true; break;
            case 15: oxygenPlan(assigned, crewStat, crewTotal); break;
            case 16: cylinderCalculator(); break;
            case 17: generateReport(user, date, shift, tags, names, hours, count, assigned, given, crewStat, crewTotal, partNames, partCnt); break;
            case 18: showFile("shift_report_" + date + "_" + shift + ".txt"); break;
            case 19: addUser(user, date, uName, uPass, uRole, uFail, uCount); break;
            case 20: unlockUser(user, date, uName, uPass, uRole, uFail, *uCount); break;
            case 21: listUsers(uName, uRole, uFail, *uCount); break;
            case 22: showLog(); break;
        }
    }
}
