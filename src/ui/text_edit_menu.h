#pragma once

#include "ui/controls/context_menu.h"
#include "ui/text_input_client.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

class Input;
class TextClipboard;

namespace luciole {

  // The values double as context menu entry ids.
  enum class TextEdit : std::uint8_t { Cut, Copy, Paste, SelectAll };

  // Byte offsets, end exclusive.
  struct TextRange {
    std::size_t start;
    std::size_t end;
  };

  // nullopt when nothing is selected.
  std::optional<TextRange> textSelection(const TextInputState& state);
  // A right press on selected text moves the caret and drops the selection. Restores the selection of `before`
  // when the caret landed inside it.
  void keepTextSelection(Input& field, const TextInputState& before);
  // Cut and Copy are disabled without a selection and in password fields.
  std::vector<ContextMenuControlEntry> textEditEntries(const Input& field);
  // The clipboard answers Paste asynchronously, so `alive` is checked before `field` is touched again.
  void runTextEdit(Input& field, TextEdit action, TextClipboard& clipboard, const std::function<bool()>& alive);

} // namespace luciole
