#include <fstream>
#include <iostream>

const char* alphabet = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";

int numberOfChar(char ch);

int comp(char* s1, char* s2) {
  int i = 0;
  while (s1[i] != '\0' && s2[i] != '\0' && s1[i] == s2[i]) {
    i++;
  }
  return s1[i] - s2[i];
}

int main(int argc, char* argv[]) {
  char* op = argv[1];

  std::ifstream in(argv[2]);
  std::ofstream out(argv[3]);

  in.seekg(0, std::ios::end);
  long fileSize = in.tellg();
  in.seekg(0, std::ios::beg);

  char* text = new char[fileSize + 1];

  in.read(text, fileSize);

  text[fileSize] = '\0';

  int bits = 0;
  unsigned long long value = 0;
  int k = 0;

  if (comp(op, (char*)"-e") == 0) {
    for (size_t i = 0; i < fileSize; ++i) {
      unsigned char c = text[i];
      value = (value << 8) | c;
      bits += 8;
      while (bits >= 5) {
        size_t index = (value >> (bits - 5)) & 0b11111;
        out << alphabet[index];
        bits -= 5;
        k++;
      }
    }
    if (bits > 0) {
      out << alphabet[(value << (5 - bits)) & 0b11111];
      k++;
    }

    while (k % 8 != 0) {
      out << '=';
      k++;
    }
  }

  else {
    for (size_t i = 0; i < fileSize; ++i) {
      int index = numberOfChar(text[i]);
      if (index == -1) {
        continue;
      }
      value = (value << 5) | index;
      bits += 5;
      while (bits >= 8) {
        out << (unsigned char)((value >> (bits - 8)) & 0b11111111);
        bits -= 8;
      }
    }
  }
  delete[] text;
  return 0;
}

int numberOfChar(char ch) {
  if ('0' <= ch && ch <= '9') {
    return ch - '0';
  }
  if (ch == 'I' || ch == 'i' || ch == 'l' || ch == 'L') {
    return 1;
  }
  if (ch == 'O' || ch == 'o') {
    return 0;
  }
  if ('A' <= ch && ch <= 'Z') {
    if (ch > 'O' && ch < 'U') {
      return ch - 'A' + 7;
    }
    if (ch > 'L' && ch < 'O') {
      return ch - 'A' + 8;
    }
    if (ch > 'I' && ch < 'L') {
      return ch - 'A' + 9;
    }
    if (ch > 'U') {
      return ch - 'A' + 6;
    }
    return ch - 'A' + 10;
  }
  if ('a' <= ch && ch <= 'z') {
    if (ch > 'o' && ch < 'u') {
      return ch - 'a' + 7;
    }
    if (ch > 'l' && ch < 'o') {
      return ch - 'a' + 8;
    }
    if (ch > 'i' && ch < 'l') {
      return ch - 'a' + 9;
    }
    if (ch > 'u') {
      return ch - 'a' + 6;
    }
    return ch - 'a' + 10;
  }
  return -1;
}