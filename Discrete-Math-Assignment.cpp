// DFDU 1503 Discrete Mathematics - Group Assignment
// Group no: 33
// Members (name and matric no): 1. Muhammad Al Mujahid (D162611768)  2.Ng Cheng Kuan (D162611827)
//                               3. Lim Ezra(D162611834)  4. Loh Ren Shen (D162611760)
//
// HOW TO USE THIS FILE
//  * Keep everything in this ONE file. Do not rename any function or change its parameters:
//    they are tested against hidden inputs.
//  * truthTable and isValidArgument are PROVIDED. Read them, understand them, use them, but do not
//    change them. You write linearSearch and binarySearch, and the code in the task functions.
//    Each member does the Design Sheet on paper BEFORE the group codes.
//  * Fill in every TODO. You may add helper functions of your own.
//  * Compile with C++11 or later, e.g.  g++ -std=c++11 -Wall -Wextra dm_assignment.cpp
//    (works in OnlineGDB, JDoodle, Code::Blocks, Visual Studio, etc.)
//  * Read the compiler warnings. They often point to a real bug.
//  * main() runs selfTest() first. All PASS does NOT mean your solution is correct;
//    it only checks the function signatures and a few simple cases.
//  * Submit this file as  GroupNo_DM_Code.cpp  together with your group PDF report.

#include <iostream>
#include <iomanip>
#include <vector>
#include <functional>
#include <chrono>
#include <string>
using namespace std;
//using namespace std::chrono;

typedef vector<bool> Assignment;                       // one truth assignment = one row
typedef vector<Assignment> Table;                      // all rows
typedef function<bool(const Assignment&)> Formula;     // a formula evaluated on one row; v[0]=first variable

bool imp(bool a, bool b) { return !a || b; }           // conditional a -> b

// ---------------------------------------------------------------- helpers (given)
string bits(const Assignment& a) {                     // prints a row as 1 0 1 ...
    string s;
    for (size_t i = 0; i < a.size(); i++) s += a[i] ? "1 " : "0 ";
    return s;
}

// ---------------------------------------------------------------- PROVIDED FUNCTIONS (do not change)
// All 2^n rows, n columns. Row 0 is all TRUE, the last row is all FALSE (textbook order).
// Column k is variable k; the first column changes slowest. (Trace truthTable(2) by hand in Part C.)
Table truthTable(int n) {
    int rows = 1 << n;
    Table T(rows, Assignment(n));
    for (int r = 0; r < rows; r++)
        for (int k = 0; k < n; k++)
            T[r][k] = !((r >> (n - 1 - k)) & 1);
    return T;
}

// valid = true if NO row makes every premise true and the conclusion false.
// counter receives every such row (every counterexample).
bool isValidArgument(const vector<Formula>& premises, const Formula& conclusion,
    int n, Table& counter) {
    Table T = truthTable(n);
    counter.clear();
    for (size_t r = 0; r < T.size(); r++) {
        bool allPremises = true;
        for (size_t k = 0; k < premises.size(); k++)
            if (!premises[k](T[r])) { allPremises = false; break; }
        if (allPremises && !conclusion(T[r])) counter.push_back(T[r]);
    }
    return counter.empty();
}
/**
 * 1. I created a structure to store each case of arguments
 *
 */
struct Argument {
private:
    string name_;
    vector<Formula> premises_;
    Formula conclusion_;
    int n_;
    string rule_;
    vector<string> vars_{ name_ }; // store argument's name first and next store variables' name

public:
    Argument(string name, vector<Formula> premises, Formula conclusion, int n, string rule,
        vector<string> vars) : name_(name),
        premises_(premises),
        conclusion_(conclusion), n_(n), rule_(rule) {
        for (auto& v : vars) { vars_.push_back(v); }
    }

    void testArgument(vector<pair<vector<string>, Table> >& counters) {
        Table counter;
        bool isValid = isValidArgument(premises_, conclusion_, n_, counter);
        printf("  %s\t  %s \t%s\n", name_.c_str(), isValid ? "valid" : "invalid", rule_.c_str());


        if (!counter.empty()) {
            counters.emplace_back(vars_, counter);
        }
    }
};

// 1. to simplify all premises(too much & complicated) as parameters that be used in isValidArgument():
//      I wrote down all of the premises/arguments that I will use, in Formula form
/**
 *@param i position in a row
 */
Formula var_(int i) {
    return [i](const Assignment& a) {
        return a.at(i);
        };
}

/**
 *  p and q : determine the variables whether have a symbol "not" in front on it
 * @param p (0 = not)
 * @param q (0 = not)
 * @param i first position
 * @param j second position
 */
Formula imp_(bool p, bool q, int i, int j) {
    return [p, q, i, j](const Assignment& a) {
        return imp(p == a.at(i), q == a.at(j));
        };
}

/**
 *
 * @param i first position
 * @param j second position
 */
Formula and_(int i, int j) {
    return [i, j](const Assignment& a) { return a.at(i) && a.at(j); };
}

/**
 * @param i position
 */
Formula not_(int i) {
    return [i](const Assignment& a) { return !a.at(i); };
}

/**
 * @param i first position
 * @param j second position
 */
Formula or_(int i, int j) {
    return [i, j](const Assignment& a) { return a.at(i) || a.at(j); };
}

// ---------------------------------------------------------------- YOUR FUNCTIONS
// Task 3.1. (YOU WRITE THIS, from your flowchart) Positions are 1-based; return 0 if x is absent.
// count = number of list elements examined (one per loop iteration).
int linearSearch(const vector<int>& A, int x, int& count) {
    count = 0;
    // TODO
    int idx = 0;
    for (int i = 0; i < A.size(); i++) {
        count++;
        if (A[i] == x) {
            idx = i + 1;
            break;
        }
    }

    return idx;
    //(void)A; (void)x;
    //return 0;
}

// Binary search on a sorted list. You MUST use  mid = (lo + hi) / 2  with lo = 1 and hi = n,
// and the element at position mid is A[mid - 1].
int binarySearch(const vector<int>& A, int x, int& count) {
    //    // TODO
    count = 0;
    int lo = 1, hi = (int)A.size();
    while (lo <= hi) {
        count++;
        int mid = (lo + hi) / 2;
        if (x == A[mid - 1]) {
            return mid;
        }
        else if (x > A[mid - 1]) {
            lo = mid + 1;
        }
        else {
            hi = mid - 1;
        }
    }
    return 0;

    // (void)A; (void)x;
     //return 0;
}

// ---------------------------------------------------------------- TASKS (write your code here)
bool FormA(const Assignment& A) {
    bool p = A.at(0);
    bool q = A.at(1);
    bool r = A.at(2);
    return p && (q || r);
}

bool eqn1(const Assignment& A) {
    bool p =  A.at(0), q = A.at(1), r = A.at(2);
    return !(!p || !(q || r));
}
bool eqn2(const Assignment& A) {
    bool p = A.at(0), q = A.at(1), r = A.at(2);
    return (p && q) || (p && r);
}
bool eqn3(const Assignment& A) {
    bool p = A.at(0), q = A.at(1), r = A.at(2);
    return (p || q) && (p || r);
}

bool grant(const Assignment& A) {
    bool p = A.at(0), q = A.at(1), r = A.at(2);
    return p && q || r;
}
void task1() {
    cout << "=== TASK 1 ===\n";
    // p = user is authenticated, q = user has admin role, r = request from campus network
    // Design Sheet first: symbols, formula A, your hand-made truth table, your predictions for (i)-(iii).
    // TODO 1.1 define the policy formula A as a Formula (v[0]=p, v[1]=q, v[2]=r)
        cout << "printing using truthTable() function\n";
        Table T = truthTable(3);    // TODO 1.2 use truthTable(3) to print the complete truth table of A, then compare it with your hand table
        Formula A1 = FormA, E1 = eqn1, E2 = eqn2, E3 = eqn3;
        int power = 1 << 3;
        cout << "p\tq\tr\tA\n";
        for (int r = 0; r < power; r++) {
            for (int k = 0; k < 3; k++) {
                cout << T[r][k] << "\t";
            }
            cout << A1(T[r]) << "\n";
        }
        // side note A1 is defined as a formula which was defined as a function hence why its A1(T[r]), T[r] acts as the argument which is const Assignment& A
        cout << "\nFor equivalances:\nA\tcounterexample\n";
        for (int r = 0; r < power; r++) {
            for(int k = 0; k < 3; k++){
                if (A1(T[r]) != E1(T[r]) ) {
                    //cout << T[r][k] << "\nloop where r and k is respectively:\t" << r  << "," << k << "\n";
                    //Tvalue = 1;
                    cout << "\n" << A1(T[r]) << "\t\t" << E1(T[r]) << "(equation = !(!p || !(q || r)))";
                }
                if (A1(T[r]) != E2(T[r])) {
                    //cout << T[r][k] << "\nloop where r and k is respectively:\t" << r << "," << k << "\n";
                    //Tvalue = 2;
                    cout << "\n" << A1(T[r]) << "\t\t" << E2(T[r]) << "(equation  = (p && q) || (p && r))";
                }
                else if (A1(T[r]) != E3(T[r])) {
                    //cout << T[r][k] << "\nloop where r and k is respectively:\t" << r << "," << k << "\n";
                    //Tvalue = 3;
                    cout << "\n" << A1(T[r]) << "\t\t" << E3(T[r]) << "\t(equation = (p || q) && (p || r))";
                }
            }
            //if (Tvalue == 1) {
            //    cout << "\n" << A1(T[r]) << "\t" << E1(T[r]);
            //}
            //else if (Tvalue == 2) {
            //    cout << "\n" << A1(T[r]) << "\t" << E2(T[r]);
            //}
            //else if (Tvalue == 3) {
            //    cout << "\n" << A1(T[r]) << "\t" << E3(T[r]);
            //}
        }
        cout << "\n\nShows that the other equation ((i) and (ii)) are equivalent to the original formula A,\n";
        cout << "p\tq\tr\tA\tA(i)\tA(ii)\n";
        for (int r = 0; r < power; r++) {
            for (int k = 0; k < 3; k++) {
                cout << T[r][k] << "\t";
            }
            cout << A1(T[r]) << "\t" << E1(T[r]) << "\t" << E2(T[r]) << "\n";
        }

    // TODO 1.3 test equivalence (i), (ii), (iii) row by row; print the counterexample rows
    // TODO 1.4 the junior developer wrote:   bool grant = p && q || r;
        Formula dev = grant;
        //          print every row where it disagrees with A, then write the corrected statement
        cout << "\na junior developer wrote\" bool grant = p && q || r\" instead of \"p && ( q || r)\"\n";
        cout << "the following tables prints all the row and only prints the results that disagrees with A\n";
        cout << "p\tq\tr\tA\tgrant\n";
        for (int i = 0; i < power; i++) {
            for (int r = 0; r < 3; r++) {
                cout << T[i][r] << "\t";
            }
            if (A1(T[i]) != dev(T[i])) {
                cout << A1(T[i]) << "\t  " << dev(T[i]);
            }
            cout << "\n";
        }
        //for (int r = 0; r < power; r++) {
        //    for (int k = 0; k < 3; k++) {
        //        cout << T[r][k] << "\t";
        //    }
        //    if (A1(T[r]) != dev(T[r])) {
        //    cout << A1(T[r])  << "\n";
        //    }
        //}

}

void task2() {
    cout << "=== TASK 2 ===\n";
    // Design Sheet first: your symbols, formulas and predicted validity (with rule or fallacy) for A1-A4.
    // TODO 2.1 define A1..A4 as Formulas, then call isValidArgument on each
    // TODO 2.3 print a results table; for each invalid argument print its counterexample row

    printf("----------------------------------------------------------\n");
    printf("Argument  Result   \tRule/Fallacy\n");
    printf("----------------------------------------------------------\n");
    vector<pair<vector<string>, Table> > counters;

    vector<Formula> premA1{ {imp_(1, 0, 0, 1)}, {var_(0)} }; // d = 0, r = 1;
    Argument A1("A1", premA1, not_(1), 2, "modus ponens", { "d", "r" });
    A1.testArgument(counters);


    vector<Formula> premA2{ {imp_(1, 1, 0, 1)}, {var_(1)} }; // w = 0, c = 1;
    Argument A2("A2", premA2, var_(0), 2, "affirming the consequent", { "w", "c" });
    A2.testArgument(counters);


    vector<Formula> premA3{ {imp_(1, 1, 0, 1)}, not_(1) }; //  position   i : 0  a : 1
    Argument A3("A3", premA3, not_(0), 2, "modus tollens", { "i", "a" });
    A3.testArgument(counters);

    vector<Formula> premA4{ or_(0, 1), not_(0), imp_(1, 1, 1, 2) }; // position  f : 0  b : 1  e : 2
    Argument A4("A4", premA4, var_(2), 3, "disjunctive syllogism + modus ponens", { "f", "b", "e" });
    A4.testArgument(counters);


    printf("----------------------------------------------------------\n");
    printf("Counterexamples:\n");
    for (auto& l : counters) {
        printf("%s:\n", l.first.at(0).c_str());
        for (auto& r : l.second) {
            for (size_t i = 1; i < l.first.size(); i++) {
                printf("%s = %s  ", l.first.at(i).c_str(), r.at(i - 1) ? "1" : "0");
            }
            printf("\n");
        }
    }
}

void task3() {
    cout << "=== TASK 3 ===\n";
    //    // Design Sheet first: a flowchart (or pseudocode) of both searches, and a hand trace of
    //    //                     binary search for target 11 on {2,4,...,20}.
    //    // TODO 3.2 test both searches on A = {2,4,...,20} (targets 2, 20, 10, 11, 1, 30) and on a
    //    //          list of one element (target present and absent). Print idx and count for each test.
    int count = 0, count2 = 0;
    vector<int> A = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20 };
    int target, idxLinear, idxBinary;
    //cout << "search method\tindex\tcount" << endl;
    //cout << "Linear search\t" << idxLinear << "\t" << count << endl;
    //cout << "Binary search\t" << idxBinary << "\t" << count << endl;
    cout << "Target\tLinear\tBinary\tLinear count\tBinary count";
    for (int i = 0; i < 8; i++) {

            switch (i) {
                case 0:
                    target = 2;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 1:
                    target = 20;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 2:
                    target = 10;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 3:
                    target = 11;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 4:
                    target = 1;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 5:
                    target = 30;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 6:
                    target = 10;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;
                case 7:
                    target = 5;
                    idxLinear = linearSearch(A, target, count);
                    idxBinary = binarySearch(A, target, count2);
                    cout << "\n" << target << "\t" << idxLinear << "\t" << idxBinary << "\t     " << count << "\t\t    " << count2;
                    break;

            }
    }
}

void taskC() {
    cout << "\n=== PART C2 ===\n";
    // TODO time the PROVIDED truthTable(n) (and a pass over its rows) for n = 10, 12, 14, 16, 18 using
    int n;
    cout << "Please enter the value of n:\t";
    cin >> n;
    int rows = 1 << n;
    chrono::time_point<chrono::steady_clock> start = chrono::steady_clock::now();
    truthTable(n);
    chrono::time_point<chrono::steady_clock> end = chrono::steady_clock::now();
    auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start);
    std::cerr << "\nelapsed time:\t" <<  elapsed << "\nRows:\t" << rows;
    //      <chrono>. Print n, 2^n and the time, then estimate the rows needed for n = 40.
}

// ---------------------------------------------------------------- self test (signatures only)
void check(const string& name, bool ok) { cout << (ok ? "  PASS  " : "  FAIL  ") << name << "\n"; }

void selfTest() {
    cout << "Self test (checks signatures and a few simple cases only):\n";
    Table c;
    int cnt = 0;
    check("truthTable(3) has 8 rows", truthTable(3).size() == 8);
    check("isValidArgument: p |- p is valid",
        isValidArgument({ [](const Assignment& v) { return (bool)v[0]; } },
            [](const Assignment& v) { return (bool)v[0]; }, 1, c));
    check("linearSearch finds 15 at position 3 after 3 steps", linearSearch({ 4, 8, 15 }, 15, cnt) == 3 && cnt == 3);
    check("binarySearch finds 8 at position 2 after 1 step", binarySearch({ 4, 8, 15 }, 8, cnt) == 2 && cnt == 1);
    cout << "\n";
}

int main() {
    selfTest();
    task1();
    task2();
    task3();
    taskC();
    return 0;
}
