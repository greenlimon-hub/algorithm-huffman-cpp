#include "huffman.h"

int main() {
  encode_text("input.txt", "output.huff");
  decode_text("output.huff", "decoded.txt");
}