/**
 * @file main.cpp
 * @author Eunki Hong (h.pichulia@gmail.com)
 * @brief Base code for test and solve the problems
 * @version 0.2
 * @date 2024-08-24
 *
 * @copyright Copyleft (c) 2024
 */

/// pre-define area to control the program.

#define TC_TYPE (2) // 0 : Read single input/output file, (sample_input.txt / sample_output.txt)
                    // 1 : Read multiple input/output files, (input/input{#num}.txt / output/output{#num}.txt)
                    // 2 : Use stdin and stdout. For test at online judge system.

#define TC_GEN  (0) // 0 : read generated tc.
                    // 1 : generate tc.

#define TC_TEST (1 && (!TC_GEN) && (TC_TYPE != 2)) // 0 : print only.
                                                   // 1 : test program output is same as already exist output.

// End of pre-define

#include<stdio.h>
#include<stdarg.h>
#include<time.h>
#include<vector>
#include<algorithm>
#include<queue>
#include<string>
#include<unordered_set>
#include<unordered_map>
#include<set>
#include<random>
#include<assert.h>
#include<sstream>
#include<stdarg.h>

using namespace std;
using pii = pair<int, int>;
using lld = long long int;
using lf = double;

/// Helper area

namespace
{
mt19937 rnd;
void setseed(lld z)
{
    rnd = mt19937(z);
}

int nextint(int s, int t)
{
    assert(s <= t);
    return (int)(rnd()%(t-s+1))+s;
}

inline void ensuref(bool cond, const char *format, ...)
{
    if (!cond)
    {
        va_list ap;
        va_start(ap, format);
        vprintf(format, ap);
        va_end(ap);
        assert(false);
    }
}

#if (TC_TYPE == 0) || (TC_TYPE == 1)
#define tprintf(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
#define tprintf(fmt, ...)
#endif

static int line_number = 1;

bool read_word(FILE* fp, string& res, char eow)
{
    res.clear();
    char c;
    while(1)
    {
        int ret = fscanf(fp,"%c",&c);
        if(ret == -1) return false;
        if(c == 10 || c == eow)break;
        res.push_back(c);
    }
    if(eow != c)
    {
        printf("[Line %d] Validate fail! end of word is [%d] but expect eow is [%d]\n", line_number, c, eow);
        assert(false);
    }
    if(c == 10) ++line_number;
    return true;
}

bool read_line(FILE* fp, string& res)
{
    res.clear();
    char c;
    while(1)
    {
        int ret = fscanf(fp,"%c",&c);
        if(ret == -1) return false;
        if(c == 10)break;
        res.push_back(c);
    }
    ++line_number;
    return true;
}

bool read_int(FILE* fp, int& res, char eow)
{
    char c;
    res = 0;
    bool is_minus = false;
    bool is_first = true;
    while(1)
    {
        int ret = fscanf(fp,"%c",&c);
        if(ret == -1) return false;
        if(is_first && !is_minus && c == '-'){
            is_minus = true;
        }
        else if(c >='0' && c <= '9'){
            is_first = false;
            res = (res * 10 + c - '0');
        }
        else{
            break;
        }
    }
    if(is_minus) res = -res;
    if(is_first)
    {
        printf("[Line %d] Validate fail! There is no integer here!\n", line_number);
        assert(false);
    }
    if(eow != c)
    {
        printf("[Line %d] Validate fail! end of int is [%d] but expect eow is [%d]\n", line_number, c, eow);
        assert(false);
    }
    if(c == 10) ++line_number;
    return true;
}

bool read_long(FILE* fp, lld& res, char eow)
{
    char c;
    res = 0;
    bool is_minus = false;
    bool is_first = true;
    while(1)
    {
        int ret = fscanf(fp,"%c",&c);
        if(ret == -1) return false;
        if(is_first && !is_minus && c == '-'){
            is_minus = true;
        }
        else if(c >='0' && c <= '9'){
            is_first = false;
            res = (res * 10 + c - '0');
        }
        else{
            break;
        }
    }
    if(is_minus) res = -res;
    if(is_first)
    {
        printf("[Line %d] Validate fail! There is no integer here!\n", line_number);
        assert(false);
    }
    if(eow != c)
    {
        printf("[Line %d] Validate fail! end of long is [%d] but expect eow is [%d]\n", line_number, c, eow);
        assert(false);
    }
    if(c == 10) ++line_number;
    return true;
}
}

/// End of helper area

/// IO area

///< Implement below codes for each problem!
void generate_input(int tc);    ///< Generate orig_XX. Return true if generate success.
void input_data(FILE* fp);      ///< Read orig_XX from fp. Return true if read success.
void print_input_data(FILE* fp);///< Write orig_XX to fp
void copy_origin_data();        ///< Copy from orig_XX to real input data. We need to copy origin data, to validation and print.

void output_data(FILE* fp); 
void judge_output_data(FILE* fp);

namespace VALIDATE
{
void validate_input();
} // namespace VALIDATE

// INPUT AREA

bool input_file(int tc)
{
    bool ret = false;

#if (TC_TYPE == 0)
    if(tc == 1) return ret;
    FILE* fp = fopen("sample_input.txt", "rb");
#elif (TC_TYPE == 1)
    char filename[199];
    sprintf(filename, "input/input%d.txt", tc);
    FILE* fp = fopen(filename, "rb");
    if(fp == NULL)
    {
        printf("No such file %s\n",filename);
        return ret;
    }
#elif (TC_TYPE == 2)
    if(tc == 1) return ret;
    FILE* fp = stdin;
#endif
    input_data(fp);

#if (TC_TYPE == 2)
    if(false) ///< We should not check EOF validation when we try to judge
#endif
    {
        char c;
        if(fscanf(fp,"%c",&c) == 1)
        {
            printf("c : %d %c\n", static_cast<int>(c), c);
            printf("Validate file! not finished with EOF!\n");
            assert(false);
        }
    }

#if (TC_TYPE == 0) || (TC_TYPE == 1)
    fclose(fp);
#endif

    ret = true;

    return ret;
}

void print_input_file(int tc)
{
#if (TC_TYPE == 0)
    FILE* fp = fopen("sample_input.txt", "wb");
#elif (TC_TYPE == 1)
    char filename[199];
    sprintf(filename, "input/input%d.txt", tc);
    FILE* fp = fopen(filename, "wb");
#elif (TC_TYPE == 2)
    assert(false);
    FILE* fp = stdin;
#endif

    print_input_data(fp);

#if (TC_TYPE == 0) || (TC_TYPE == 1)
    fclose(fp);
#endif
}

bool input(int tc)
{
    bool ret = true;
#if TC_GEN
    generate_input(tc);
#else
    ret = input_file(tc);
#endif
    if(!ret) return ret;
    VALIDATE::validate_input();
    
#if TC_GEN
    print_input_file(tc);
#endif

    copy_origin_data();

    return ret;
}

// OUTPUT AREA

void print_file(int tc)
{
#if (TC_TYPE == 0)
    FILE* fp = fopen("sample_output.txt", "rb");
#elif (TC_TYPE == 1)
    char filename[199];
    sprintf(filename, "output/output%d.txt", tc);
    FILE* fp = fopen(filename, "wb");
#elif (TC_TYPE == 2)
    FILE* fp = stdout;
#endif
    output_data(fp);

#if (TC_TYPE == 0) || (TC_TYPE == 1)
    fclose(fp);
#endif
}

void test_output_file(int tc)
{
#if (TC_TYPE == 0)
    FILE* fp = fopen("sample_output.txt", "rb");
#elif (TC_TYPE == 1)
    char filename[199];
    sprintf(filename, "output/output%d.txt", tc);
    FILE* fp = fopen(filename, "rb");
#elif (TC_TYPE == 2)
    assert(false);
    FILE* fp = stdout;
#endif

    judge_output_data(fp);

#if (TC_TYPE == 0) || (TC_TYPE == 1)
    fclose(fp);
#endif
}

void output(int tc)
{
#if TC_GEN
    print_file(tc);
#else
#if TC_TEST
    test_output_file(tc);
#else
    output_data(stdout);
#endif
#endif
}

/// End of IO

/**************************
* Below codes are depends *
* on each problems.       *
* Implements them!        *
**************************/

// Constraint for data.
#define MIN_N 1
#define MAX_N 100000
#define MIN_M 1
#define MAX_M 1000000000

struct Query
{
    string type;
    string dir;
    int k;
};

// input
int n, m;
Query q[MAX_N];

// original input
int orig_n, orig_m;
Query orig_q[MAX_N];

// output
lld res;

/// Custom Functions per each problems
void generate_input(int tc)
{
    assert(false && "Generate TC not implemented!");
}
void input_data(FILE* fp)
{
    ::read_int(fp, orig_n, 32);
    ::read_int(fp, orig_m, 10);
    for(int i=0;i<orig_n;i++){
        ::read_word(fp, orig_q[i].type, 32);
        ::read_word(fp, orig_q[i].dir, 32);
        ::read_int(fp, orig_q[i].k, 10);
    }
}
void print_input_data(FILE* fp)
{
    assert(false && "Generate TC not implemented!");
}
void copy_origin_data()
{
    n = orig_n;
    m = orig_m;
    for(int i=0;i<n;i++){
        q[i] = orig_q[i];
    }
}

void output_data(FILE* fp)
{
    fprintf(fp, "%lld%c", res, 10);
}
void judge_output_data(FILE* fp)
{
    lld expect_res;
    ::read_long(fp, expect_res, 10);
    ensuref(res == expect_res, "Judge result failed! your answer : %lld, expect answer : %lld\n", res, expect_res);
}

namespace VALIDATE
{
void validate_input()
{
    copy_origin_data();

    ensuref(MIN_N <= n && n <= MAX_N, "N");
    ensuref(MIN_M <= m && m <= MAX_M, "M");

    int cm = m;
    for(int i=0;i<n;i++){
        ensuref(q[i].type == "D" || q[i].type == "I", "Q[%d].type", i);
        ensuref(q[i].dir == "L" || q[i].dir == "R", "Q[%d].dir", i);
        if(q[i].type == "D"){
            cm -= q[i].k;
        }
        else{
            cm += q[i].k;
        }
        ensuref(1 <= cm && cm <= MAX_M, "Lance range after Q[%d]", i);
    }
}
} // namespace VALIDATE

/// Solutions implement
#if 0
namespace SOL_MAIN
{
int d[2][MAX_M];
void process()
{
    int i, j, k;
    res = 0;
    int cur=0;
    int nxt=1;
    for(i=0;i<m;i++){
        d[cur][i] = i;
    }
    int cm = m;
    for(int qi = 0; qi < n; qi++){
        if(q[qi].type == "D"){
            if(q[qi].dir == "L"){
                for(i=0; i<cm-q[qi].k; i++){
                    d[nxt][i] = d[cur][i + q[qi].k];
                }
                cur ^= 1;
                nxt ^= 1;
            }
            else{
            }
            cm -= q[qi].k;
        }
        else{
            if(q[qi].dir == "L"){
                for(i=0;i<cm;i++){
                    d[nxt][i+q[qi].k] = d[cur][i];
                }
                for(i=0;i<q[qi].k;i++){
                    d[nxt][i] = d[cur][0] + (q[qi].k - i);
                }
                cur ^= 1;
                nxt ^= 1;
            }
            else{
                for(i=0;i<cm;i++){
                    d[nxt][i] = d[cur][i];
                }
                for(i=cm;i<cm+q[qi].k;i++){
                    d[nxt][i] = d[cur][cm-1] + i-cm+1;
                }
                cur ^= 1;
                nxt ^= 1;
            }
            cm += q[qi].k;
        }
    }
    res = d[cur][0];
}
} // namespace SOL_MAIN
#endif
namespace SOL_FAST
{
void process()
{
    int i, j, k;
    res = 0;
    int cm = m;
    lld cc = 0;
    lld coffset = 0;
    for(int qi = 0; qi < n; qi++){
        if(q[qi].type == "D"){
            cm -= q[qi].k;
            if(q[qi].dir == "L"){
                cc -= q[qi].k;
                if(cc < 0){
                    coffset -= cc;
                    cc = 0;
                }
            }
            else{
                if(cc >= cm){
                    coffset += (cc - cm + 1);
                    cc = cm - 1;
                }
            }
        }
        else{
            cm += q[qi].k;
            if(q[qi].dir == "L"){
                cc += q[qi].k;
            }
            else{
            }
        }
    }
    res = coffset + cc;
}
} // namespace SOL_FAST
#if 0
namespace TLE_ONMM
{
int d[2][MAX_M];
void update(int cur, int cl, int nxt, int nl, int noffset)
{
    int i, j, k;
    for(i=0;i<nl;i++){
        d[nxt][i] = MAX_M * MAX_N + 1; /// inf
    }
    for(i=0;i<cl;i++){
        for(j=0;j<nl;j++){
            int dist = abs(j + noffset - i);
            d[nxt][j] = min(d[nxt][j], d[cur][i] + dist);
        }
    }
}
void process()
{
    int i, j, k;
    res = 0;
    int cur=0;
    int nxt=1;
    for(i=0;i<m;i++){
        d[cur][i] = i;
    }
    int cm = m;
    for(int qi = 0; qi < n; qi++){
        if(q[qi].type == "D"){
            if(q[qi].dir == "L"){
                update(cur, cm, nxt, cm - q[qi].k, q[qi].k);
            }
            else{
                update(cur, cm, nxt, cm - q[qi].k, 0);
            }
            cm -= q[qi].k;
        }
        else{
            if(q[qi].dir == "L"){
                update(cur, cm, nxt, cm + q[qi].k, -q[qi].k);
            }
            else{
                update(cur, cm, nxt, cm + q[qi].k, 0);
            }
            cm += q[qi].k;
        }
        cur ^= 1;
        nxt ^= 1;
    }
    res = d[cur][0];
}
} // namespace TLE_ONMM
#endif
/// End of solutions implement

int main()
{
    int tc = 0;

    setseed(0x6fad722dcc3fe762LL);

    while(input(tc))
    {
        long t1, t2;
        t1 = clock();
        //SOL_MAIN::process();
        SOL_FAST::process();
        //TLE_ONMM::process();
        t2 = clock();
        output(tc);
#if (TC_TYPE != 2)
        tprintf("test tc %d done. spend [%lf] ms\n", tc + 1, static_cast<double>(t2 - t1) / CLOCKS_PER_SEC * 1000.0f);
#endif
        tc++;
    }
}