#include "utils/popup_text.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

POLYBAR_NS

namespace popup_text {

string shell_quote(const string& value) {
  string result{"'"};

  for (char c : value) {
    if (c == '\'') {
      result += "'\\''";
    } else {
      result += c;
    }
  }

  result += "'";
  return result;
}

vector<string> split_terse(const string& line) {
  vector<string> fields;
  string current;
  bool escaped = false;

  for (char c : line) {
    if (escaped) {
      current += c;
      escaped = false;
    } else if (c == '\\') {
      escaped = true;
    } else if (c == ':') {
      fields.push_back(current);
      current.clear();
    } else {
      current += c;
    }
  }

  fields.push_back(current);
  return fields;
}

vector<string> split_lines(const string& text) {
  vector<string> lines;
  string current;

  for (char c : text) {
    if (c == '\n') {
      if (!current.empty()) {
        lines.push_back(current);
        current.clear();
      }
    } else if (c != '\r') {
      current += c;
    }
  }

  if (!current.empty()) {
    lines.push_back(current);
  }

  return lines;
}

string lower_copy(string value) {
  std::transform(value.begin(), value.end(), value.begin(),
      [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  return value;
}

string truncate_text(const string& text, size_t max_chars) {
  size_t count = 0;

  for (size_t i = 0; i < text.size(); i++) {
    if ((static_cast<unsigned char>(text[i]) & 0xC0) != 0x80) {
      if (count == max_chars) {
        return text.substr(0, i) + "…";
      }
      count++;
    }
  }

  return text;
}

/**
 * Decodes a JSON string value starting at the opening quote. Handles the
 * common escapes used by mpv (quote, backslash, newline, carriage return,
 * tab) and leaves everything else unchanged.
 */
string json_decode_string(const string& json, size_t& pos) {
  string result;
  if (pos >= json.size() || json[pos] != '"') {
    return result;
  }

  pos++;
  while (pos < json.size()) {
    if (json[pos] == '"') {
      pos++;
      break;
    }

    if (json[pos] == '\\' && pos + 1 < json.size()) {
      const char next = json[++pos];
      result += next == 'n' ? '\n' : next == 'r' ? '\r' : next == 't' ? '\t' : next;
      pos++;
      continue;
    }

    result += json[pos++];
  }

  return result;
}

/**
 * Extracts a raw scalar (string or number) for a key from a JSON object.
 */
string json_value(const string& json, const string& key) {
  const string pattern = "\"" + key + "\"";
  const size_t key_pos = json.find(pattern);
  if (key_pos == string::npos) {
    return {};
  }

  const size_t colon = json.find(':', key_pos + pattern.size());
  if (colon == string::npos) {
    return {};
  }

  size_t pos = colon + 1;
  while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) {
    pos++;
  }

  if (pos < json.size() && json[pos] == '"') {
    return json_decode_string(json, pos);
  }

  size_t end = pos;
  while (end < json.size() && (std::isdigit(static_cast<unsigned char>(json[end])) || json[end] == '.' ||
             json[end] == '-' || json[end] == '+')) {
    end++;
  }

  return json.substr(pos, end - pos);
}

double to_double(const string& value, double fallback) {
  try {
    return std::stod(value);
  } catch (const std::exception&) {
    return fallback;
  }
}

}  // namespace popup_text

POLYBAR_NS_END
