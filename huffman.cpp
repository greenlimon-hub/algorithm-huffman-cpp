#include <vector>
// #include <string>  - it's been already included in huffman.h
#include <fstream>
#include <iostream>
#include <algorithm>
#include "huffman.h"
using namespace std; 

typedef unsigned char byte;

struct Node {
  char c;
  int freq;
  Node* left;
  Node* right;

  Node(char c, int freq)
    : c(c), freq(freq)
    , left(nullptr), right(nullptr)
  { }
};

vector<int> compute_freq(string const& text) {
  vector<int> f(ALPH_SIZE, 0);

  for (int i = 0; i < (int)text.size(); i++) {
    f[(byte)text[i]]++;
  }

  cout << "FREQUENCES:" << endl;
  for (int c = 0; c < ALPH_SIZE; c++) {
    if (f[c] != 0) {
      cout << (char)c << ": " << f[c] << endl;
    }
  }
  return f;
}

void print_tree(Node* t, int depth = 0) {
  if (t == nullptr) {
    return;
  }
  print_tree(t->right, depth + 1);
  cout << string(depth * 2, ' ') << "(" << (t->c != '\n' ? string(1, t->c) : "\\n") << ", " << t->freq << ")" << endl;
  print_tree(t->left, depth + 1);
}

bool tree_less(Node* a, Node* b) {
  return a->freq > b->freq;
}

Node* build_tree(vector<int> const& freq) {
  vector<Node*> forest;
  for (int c = 0; c < ALPH_SIZE; c++) {
    if (freq[c] != 0) {
      Node* node = new Node(c, freq[c]);
      forest.push_back(node);
    }
  }
  
  int n = (int)forest.size();
  for (; n > 1; n--) {
    sort(forest.begin(), forest.end(), tree_less);

    Node* node = new Node('?', forest[n - 2]->freq + forest[n - 1]->freq);
    node->left = forest[n - 2];
    node->right = forest[n - 1];
    forest.pop_back();
    forest[n - 2] = node;
  }
  cout << "\nTREE:" << endl;
  print_tree(forest[0]);
  return forest[0];
}

string path;
vector <string> codes;

void traverse(Node* t){
  if (t->left == nullptr) {
    // cout << path << " " << t->c << std::endl;
    codes[(byte)t->c] = path;
    return;
  }
  path += '0';
  traverse(t->left);
  path.pop_back();

  path += '1';
  traverse(t->right);
  path.pop_back();
}

vector<string> build_codes(Node* root) {
  codes.assign(ALPH_SIZE, "");
  traverse(root);
  cout << "\ncodes: " << endl;
  for (int c = 0; c < ALPH_SIZE; c++) {
    if (codes[c] != "") {
      if (c == '\n') {
        cout << (c != '\n' ? string(1, c) : "\\n") << ": " << codes[c] << endl;
      }
    }
  }
  return codes;
}

void encode_text(string const& input_file, string const& output_file) {
  // Read input text
  ifstream input(input_file);
  if (!input) {
    cerr << "No file '" << input_file << "'!" << endl;
    return;
  }
  input >> std::noskipws;
  string text;
  for (char c; input >> c; ) {
    text += c;
  }
  cout << "input text: " << text << endl;
  // Compute frequences
  vector<int> freq = compute_freq(text);

  // Build tree
  Node* root = build_tree(freq);

  // Build code table
  vector<string> codes = build_codes(root);

  // Encode text to output file
  ofstream output(output_file);
  string bits;
  for (char c: text) {
    bits += codes[(byte)c];
  }
  output << bits << endl;
  for (int c = 0; c < ALPH_SIZE; c++) {
    if (freq[c] != 0) {
      output << c << " " << freq[c] << endl;
    }
  }
  cout << "\nEncoded: " << bits << endl;

  int tn = (int)text.size(), bn = (int)bits.size();
  double percentage = 100.0 * bn / (8 * tn);
  cout << "Compressed from 8 * " << text.size() << " = " << 8 * tn << " bits to " << bits.size() << " bits ("
        << percentage << "%)" << endl;
}

void decode_text(string const& input_file, string const& output_file) {
  ifstream input(input_file);
  string decoded;
  string text;
  input >> text;
  vector<int> freq(ALPH_SIZE);
  for (int c, f; input >> c >> f; ) {
    freq[c] = f;
  }
  cout << "\nFREQUENCES: " << endl;
    for (int c = 0; c < ALPH_SIZE; c++) {
        if (freq[c] != 0) {
            if ((char)c != '\n') {
                cout << (char)c << ": " << freq[c] << endl;
            } else {
                cout << "\\n" << ": " << freq[c] << endl;
            }
        }
    }
  // указание на корень
  Node* root = build_tree(freq);
  // бегающий указатель
  Node* ptr = root;
  for (char c : text) {
        if (c == '0') {
            ptr = ptr->left;
        } else {
            ptr = ptr->right;
        }
        if (ptr->left == nullptr) {
            decoded += ptr->c;
            ptr = root;
        }
    }
  cout << "\nDECODED: " << decoded << endl;
    ofstream output(output_file);
    output << decoded;
    output.close();
}