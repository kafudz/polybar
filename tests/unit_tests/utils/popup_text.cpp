#include "utils/popup_text.hpp"

#include <cmath>

#include "common/test.hpp"

using namespace polybar;
using namespace polybar::popup_text;

TEST(PopupText, shell_quote) {
  EXPECT_EQ("''", shell_quote(""));
  EXPECT_EQ("'abc'", shell_quote("abc"));
  EXPECT_EQ("'a b'", shell_quote("a b"));
  EXPECT_EQ("'it'\\''s'", shell_quote("it's"));
  EXPECT_EQ("'$(rm -rf ~); `x` \"y\"'", shell_quote("$(rm -rf ~); `x` \"y\""));
  EXPECT_EQ("'a\nb'", shell_quote("a\nb"));
}

TEST(PopupText, split_terse) {
  EXPECT_EQ((vector<string>{""}), split_terse(""));
  EXPECT_EQ((vector<string>{"a", "b", "c"}), split_terse("a:b:c"));
  EXPECT_EQ((vector<string>{"", ""}), split_terse(":"));
  EXPECT_EQ((vector<string>{"a:b", "c"}), split_terse("a\\:b:c"));
  EXPECT_EQ((vector<string>{"a\\", "b"}), split_terse("a\\\\:b"));
  // Trailing lone backslash must not read out of bounds
  EXPECT_EQ((vector<string>{"ab"}), split_terse("ab\\"));
  EXPECT_EQ((vector<string>{"*", "My:Wifi", "78", "WPA2"}), split_terse("*:My\\:Wifi:78:WPA2"));
}

TEST(PopupText, split_lines) {
  EXPECT_TRUE(split_lines("").empty());
  EXPECT_TRUE(split_lines("\n\r\n").empty());
  EXPECT_EQ((vector<string>{"a", "b"}), split_lines("a\r\n\nb"));
  EXPECT_EQ((vector<string>{"a", "b"}), split_lines("a\nb\n"));
}

TEST(PopupText, lower_copy) {
  EXPECT_EQ("abc-1", lower_copy("AbC-1"));
  EXPECT_EQ("\xC3\x84", lower_copy("\xC3\x84"));  // non-ASCII bytes are left alone
}

TEST(PopupText, truncate_text) {
  EXPECT_EQ("abc", truncate_text("abc", 3));
  EXPECT_EQ("ab…", truncate_text("abcd", 2));
  EXPECT_EQ("", truncate_text("", 5));
  EXPECT_EQ("…", truncate_text("abc", 0));
  // Never cut inside a multi-byte sequence
  EXPECT_EQ("\xC3\xA4\xC3\xB6…", truncate_text("\xC3\xA4\xC3\xB6\xC3\xBC", 2));
}

TEST(PopupText, json_value) {
  const string reply = "{\"data\":\"Song \\\"X\\\"\",\"error\":\"success\",\"request_id\":4}";
  EXPECT_EQ("Song \"X\"", json_value(reply, "data"));
  EXPECT_EQ("success", json_value(reply, "error"));
  EXPECT_EQ("4", json_value(reply, "request_id"));
  EXPECT_EQ("", json_value(reply, "missing"));
  EXPECT_EQ("12.5", json_value("{\"data\": 12.5}", "data"));
  EXPECT_EQ("-3", json_value("{\"data\" : -3 }", "data"));
  // Truncated / malformed input must not crash or read out of bounds
  EXPECT_EQ("", json_value("{\"data\"", "data"));
  EXPECT_EQ("", json_value("{\"data\":", "data"));
  EXPECT_EQ("abc", json_value("{\"data\":\"abc", "data"));
  EXPECT_NO_FATAL_FAILURE(json_value("{\"data\":\"abc\\", "data"));
  EXPECT_EQ("", json_value("", "data"));
}

TEST(PopupText, json_value_ignores_key_in_string_values) {
  // The title contains the text "error": the real error field must win
  const string reply = "{\"data\":\"say \\\"error\\\":\\\"boom\\\"\",\"error\":\"success\"}";
  EXPECT_EQ("success", json_value(reply, "error"));
}

TEST(PopupText, to_double) {
  EXPECT_DOUBLE_EQ(1.5, to_double("1.5", 0.0));
  EXPECT_DOUBLE_EQ(7.0, to_double("", 7.0));
  EXPECT_DOUBLE_EQ(7.0, to_double("abc", 7.0));
  EXPECT_DOUBLE_EQ(0.0, to_double("", 0.0));
}
