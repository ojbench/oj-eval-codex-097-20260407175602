#include <bits/stdc++.h>
using namespace std;

// Build a BST from a list of integers by insertion
struct Node { int val; Node* l; Node* r; Node(int v): val(v), l(nullptr), r(nullptr) {} };

static Node* insert_bst(Node* root, int v){
    if(!root) return new Node(v);
    if(v < root->val) root->l = insert_bst(root->l, v);
    else root->r = insert_bst(root->r, v);
    return root;
}

// Reverse inorder to find k-th largest
static bool kth_largest(Node* root, int &k, int &ans){
    if(!root) return false;
    if(kth_largest(root->r, k, ans)) return true;
    if(--k == 0){ ans = root->val; return true; }
    return kth_largest(root->l, k, ans);
}

static void destroy(Node* root){
    if(!root) return; destroy(root->l); destroy(root->r); delete root;
}

// Trim helpers
static inline string trim(const string &s){
    size_t i=0,j=s.size();
    while(i<j && isspace((unsigned char)s[i])) ++i;
    while(j>i && isspace((unsigned char)s[j-1])) --j;
    return s.substr(i,j-i);
}

// Parse input like: root = [12, 5, ...], cnt = 4
// Also support lines with just numbers and k; or JSON-like formats.
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string all, line;
    vector<string> lines;
    while (getline(cin, line)) {
        if(!line.empty() && line.back()=='\r') line.pop_back();
        lines.push_back(line);
        all += line; all.push_back('\n');
    }
    if(lines.empty()) return 0;

    // Try to locate array within brackets [...]
    string s = all;
    // Remove spaces around '=' for simpler parsing
    // We'll search for first '[' and matching ']'
    size_t lb = s.find('[');
    size_t rb = string::npos;
    if(lb != string::npos){
        int depth=0; for(size_t i=lb;i<s.size();++i){ if(s[i]=='[') depth++; else if(s[i]==']'){ depth--; if(depth==0){ rb=i; break; } } }
    }

    vector<int> vals;
    int cnt = -1;
    if(lb != string::npos && rb != string::npos && rb>lb){
        string inside = s.substr(lb+1, rb-lb-1);
        // split by comma or whitespace
        string cur; 
        auto flush_num = [&](string t){
            t = trim(t);
            if(t.empty()) return;
            // allow optional quotes
            if(t.size()>=2 && (t.front()=='"' || t.front()=='\'') && t.back()==t.front()){
                t = t.substr(1, t.size()-2);
            }
            // ignore null placeholders like "null" if present (not expected here)
            if(t=="null" || t=="NULL" || t=="None") return;
            vals.push_back(stoi(t));
        };
        for(char c: inside){
            if(c==',' || isspace((unsigned char)c)){
                if(!cur.empty()){ flush_num(cur); cur.clear(); }
            }else{
                cur.push_back(c);
            }
        }
        if(!cur.empty()) flush_num(cur);

        // find cnt after rb by locating number tokens
        string after = s.substr(rb+1);
        // attempt to find something like cnt = number
        std::smatch m;
        std::regex re_cnt("cnt\\s*=\\s*([-+]?\\d+)");
        if(std::regex_search(after, m, re_cnt)){
            cnt = stoi(m[1]);
        } else {
            // fallback: extract last integer from the whole text
            std::regex re_int("[-+]?\\d+");
            int last = INT_MIN; bool has=false;
            for(auto it = std::sregex_iterator(s.begin(), s.end(), re_int); it != std::sregex_iterator(); ++it){
                last = stoi((*it)[0]); has=true;
            }
            if(has) cnt = last;
        }
    }

    if(vals.empty()){
        // Fallback parsing: first line numbers as array, second line k
        // Try to parse all integers from input; assume last is cnt, rest is root level order
        std::regex re_int("[-+]?\\d+");
        vector<int> nums;
        for(auto it = std::sregex_iterator(s.begin(), s.end(), re_int); it != std::sregex_iterator(); ++it){
            nums.push_back(stoi((*it)[0]));
        }
        if(!nums.empty()){
            if(cnt==-1){ cnt = nums.back(); nums.pop_back(); }
            vals = nums;
        }
    }

    // Build BST from values (values come from level-order of a BST, but insertion preserves BST)
    Node* root = nullptr;
    for(int v: vals) root = insert_bst(root, v);

    int k = cnt;
    int ans = -1;
    if(root && k>0){
        kth_largest(root, k, ans);
    }

    if(ans!=INT_MIN){
        cout << ans << "\n";
    }

    destroy(root);
    return 0;
}

