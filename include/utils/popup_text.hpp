#pragma once

#include <cstddef>

#include "common.hpp"

POLYBAR_NS

/**
 * Small, dependency free text helpers shared by the popup components. They
 * only handle untrusted text (command output, IPC replies), so they are kept
 * separate to be unit tested.
 */
namespace popup_text {
  /** Quotes a value for use as a single POSIX shell word. */
  string shell_quote(const string& value);

  /** Splits one line of `nmcli -t` output on unescaped ':' (handles "\\:" and "\\\\"). */
  vector<string> split_terse(const string& line);

  /** Splits on newlines, dropping '\r' and empty lines. */
  vector<string> split_lines(const string& text);

  string lower_copy(string value);

  /** Truncates to max_chars UTF-8 characters and appends an ellipsis if shortened. */
  string truncate_text(const string& text, size_t max_chars);

  /** Decodes the JSON string starting at json[pos] == '"' and advances pos past it. */
  string json_decode_string(const string& json, size_t& pos);

  /** Extracts a raw scalar (string or number) for a top-level style key from flat JSON. */
  string json_value(const string& json, const string& key);

  /** std::stod that returns the fallback instead of throwing. */
  double to_double(const string& value, double fallback = 0.0);
}  // namespace popup_text

POLYBAR_NS_END
