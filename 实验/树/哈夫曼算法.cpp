#include <iostream>
#include <string>
#include <cstring>
#include <climits>
using namespace std;

typedef struct HTNode {
    int weight;
    int lchild, rchlid, parent;
} HTNode, *HuffmanTree;

typedef char** HuffmanCode;

// 1. 统计输入字符串中每个字母的个数，返回不同字母种类数 n
int CaluNum(string str, int arr[]) {
    int num = 0;
    for (char s : str) {
        if (arr[s - 'a'] == 0) {
            num++;
        }
        arr[s - 'a']++;
    }
    return num;
}

// 选两个 parent==0 且 weight 最小的节点
void Select(HuffmanTree HT, int i, int& s1, int& s2) {
    int v1 = INT_MAX, v2 = INT_MAX; 
    s1 = 0;
    s2 = 0;
    for (int k = 1; k < i; k++) {
        if (HT[k].parent == 0) {
            if (HT[k].weight < v1) {
                v2 = v1; s2 = s1; v1 = HT[k].weight; s1 = k;
            } else if (HT[k].weight < v2) {
                v2 = HT[k].weight; s2 = k;
            }
        }
    }
}

// 2. 构造哈夫曼树
int CreatHuffmanTree(HuffmanTree& HT, char chMap[], string& s) {
    cin >> s;
    int arr[26] = {0};
    int n = CaluNum(s, arr);
    bool first=true;
    for (int i = 0; i < 26; i++) {
        if (arr[i] != 0) {
            if (!first) cout << " ";
            cout << char('a' + i) << ":" << arr[i];
            first = false;
        }
    }
    cout << endl;

    if (n <= 0) return 0; 

    int m = 2 * n - 1;
    HT = new HTNode[m + 1]; 

    for (int i = 1; i <= m; i++) {
        HT[i].lchild = 0;
        HT[i].rchlid = 0;
        HT[i].parent = 0;
        HT[i].weight = 0;
    }

    int idx = 1;
    for (int i = 0; i < 26; i++) {
        if (arr[i] > 0) {
            chMap[idx] = char('a' + i);
            HT[idx].weight = arr[i];
            idx++;
        }
    }

    for (int i = n + 1; i <= m; i++) {
        int s1 = 0, s2 = 0;
        Select(HT, i, s1, s2);
        HT[s1].parent = i;
        HT[s2].parent = i;
        HT[i].lchild = s1;
        HT[i].rchlid = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
    return n;
}

// 3. 求哈夫曼编码
void CreatHuffmanCode(HuffmanTree HT, HuffmanCode& HC, int n) {
    HC = new char*[n + 1];
    char* cd = new char[n + 1];
    cd[n] = '\0'; 
    for (int i = 1; i <= n; i++) {
        int start = n;
        int c = i;
        int f = HT[i].parent;
        while (f != 0) {
            --start;
            if (HT[f].lchild == c) cd[start] = '0';
            else cd[start] = '1';
            c = f;
            f = HT[f].parent;
        }
        HC[i] = new char[n - start + 1];
        strcpy(HC[i], &cd[start]);
    }
    delete[] cd;
}

// 4. 译码
string DecodeHuffman(HuffmanTree HT, int n, const char chMap[], const string& bits) {
    if (n <= 0 || bits.empty()) return "";
    int root = 2 * n - 1;
    string decoded;

    if (n == 1) { // 
        return string(bits.size(), chMap[1]);
    }

    int cur = root;
    for (char bit : bits) {
        if (bit == '0') cur = HT[cur].lchild;
        else if (bit == '1') cur = HT[cur].rchlid;
        if (cur >= 1 && cur <= n) {
            decoded += chMap[cur];
            cur = root;
        }
    }
    return decoded;
}

int main() {
    HuffmanTree HT = NULL;
    char chMap[27] = {0}; 
    string s;
    int n = CreatHuffmanTree(HT, chMap, s);
    if (n <= 0) return 0;

    // 第 2 ~ 2n 行
    for (int i = 1; i <= 2 * n - 1; i++) {
        cout << i << " " << HT[i].weight << " " << HT[i].parent << " "
             << HT[i].lchild << " " << HT[i].rchlid << endl;
    }

    HuffmanCode HC = NULL;
    CreatHuffmanCode(HT, HC, n);

    //第 2n+1 行：各字符编码
    bool first = true;
    for (int i = 1; i <= n; i++) {
        if (!first) cout << " ";
        cout << chMap[i] << ":" << HC[i];
        first = false;
    }
    cout << endl;

    //第 2n+2 行
    string encoded;
    for (char c : s) {
        for (int i = 1; i <= n; i++) {
            if (chMap[i] == c) {
                encoded += HC[i];
                break;
            }
        }
    }
    cout << encoded << endl;

    cout << DecodeHuffman(HT, n, chMap, encoded) << endl;

    return 0;
}