#include <iostream>
#include <string>
#include <windows.h>

/**
 * @param s UTF-8 text to measure.
 * @return Number of UTF-8 code points in the text.
 */
static int utf8Cols(const std::string& s) {
  // Count UTF-8 leading bytes, ignoring continuation bytes.
  int cols = 0;
  for (unsigned char c : s) {
    if ((c & 0xC0) != 0x80) cols++;
  }
  return cols;
}

/**
 * @param text Text to place on the line.
 * @param width Total line width in terminal columns.
 * @return Text prefixed with spaces to center it within the line.
 */
static std::string centerLine(const std::string& text, int width) {
  // Add half the unused terminal width before the text.
  int pad = (width - utf8Cols(text)) / 2;
  if (pad < 0) pad = 0;
  return std::string(pad, ' ') + text;
}

/**
 * @param text Text to center in the terminal.
 * @return The text with leading spaces for terminal centering.
 */
std::string center(const std::string& text) {
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  int termWidth = 80;

  if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
    termWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
  }

  return centerLine(text, termWidth);
}