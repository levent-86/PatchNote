// PatchNote -- a note-taking plugin for DAWs.

#pragma once

#define SONORE_NUM_PARAMS 0

#include <sonore/dsp.h>
#include <sonore/gfx/font_match.h>
#include <sonore/gfx/lookandfeel.h>
#include <sonore/gfx/plugin_editor.h>
#include <sonore/gfx/text_area.h>
#include <sonore/gfx/widgets.h>

#include <algorithm>
#include <memory>
#include <sonore/state_bag.h>

#include <atomic>
#include <mutex>
#include <string>

#include "note_document.h"

namespace gfx = sonore::gfx;

struct SonoreDsp {
  NoteDocument document;

  // GUI and state operations share this document.
  mutable std::mutex stateMutex;
  std::atomic<bool> stateDirty{false};

  void setNoteText(const std::string& text) {
    std::lock_guard<std::mutex> lock(stateMutex);

    if (document.text() == text) {
      return;
    }

    document.setText(text);
    stateDirty.store(true, std::memory_order_release);
  }

  std::string getNoteText() const {
    std::lock_guard<std::mutex> lock(stateMutex);
    return document.text();
  }

  // Tell the DAW that our internal state has changed.
  bool consumeStateDirty() {
    return stateDirty.exchange(false, std::memory_order_acq_rel);
  }

  // Save the note into the DAW project.
  void saveState(sonore::StateBag& bag) const {
    std::lock_guard<std::mutex> lock(stateMutex);

    bag.setInt("stateVersion", 1);
    bag.setString("noteText", document.text());
  }

  // Restore the note when the DAW loads the project.
  void loadState(const sonore::StateBag& bag) {
    const int64_t version = bag.getInt("stateVersion", 0);

    const std::string loadedText =
        version >= 1 ? bag.getString("noteText") : std::string();

    std::lock_guard<std::mutex> lock(stateMutex);

    document.setText(loadedText);
    stateDirty.store(false, std::memory_order_release);
  }

  void prepare(const sonore::ProcessSpec&) {}

#if PATCHNOTE_FX

  // Audio effect: pass the incoming audio through unchanged.
  void process(
      sonore::AudioBlock<float>&,
      const float*) {
  }

#else

  // Instrument: intentionally produces silence.
  void process(
      sonore::AudioBlock<float>& io,
      const float*,
      sonore::MidiBuffer&) {
    io.clear();
  }

#endif

  std::unique_ptr<gfx::AudioProcessorEditor>
  createEditor(const gfx::EditorHost& host);
};

#include <sonore/plugin.h>

// Catppuccin Macchiato (dark) and Latte (light).
class PatchNoteLook final : public gfx::LookAndFeel {
public:
  void setLightMode(bool light) {
    light_ = light;
  }

  gfx::Colour background() const override {
    return gfx::Colour::fromRGB(
        light_ ? 0xeff1f5u : 0x24273au);
  }

  gfx::Colour text() const override {
    return gfx::Colour::fromRGB(
        light_ ? 0x4c4f69u : 0xcad3f5u);
  }

  gfx::Colour panel() const override {
    return background();
  }

  gfx::Colour outline() const override {
    return text();
  }

  gfx::Colour dimText() const override {
    return text();
  }

  gfx::Colour accent() const override {
    return text();
  }

private:
  bool light_ = false;
};

class PatchNoteEditor final : public gfx::AudioProcessorEditor {
public:
  explicit PatchNoteEditor(SonoreDsp& dsp)
      : dsp_(dsp) {

    setLookAndFeel(&look_);

    // Monospaced font: equal-width characters.
    const auto mono =
        gfx::FontMatcher::shared().match("monospace");

    if (mono.isValid()) {
      textArea_.setFont(mono.font(16.0f));
    }

    // Restore the existing document.
    textArea_.setText(dsp_.getNoteText());

    // Keep the document updated while typing.
    textArea_.onTextChange = [this](const std::string& text) {
      dsp_.setNoteText(text);
    };

    // Theme toggle.
    themeButton_.setToggleable(true);
    themeButton_.setAccessibleValueText("Macchiato");

    themeButton_.onToggle = [this](bool light) {
      look_.setLightMode(light);

      themeButton_.setLabel(light ? "Dark" : "Light");
      themeButton_.setAccessibleValueText(
          light ? "Latte" : "Macchiato");

      textArea_.repaint();
      repaint();
    };

    addChild(&themeButton_);
    addChild(&textArea_);

    // Initial window size; not a resize lock.
    setSize(640.0f, 360.0f);
  }

  void paint(gfx::Graphics& g) override {
    g.fillAll(look_.background());
  }

  void resized() override {
    const gfx::Rect area = localBounds();

    themeButton_.setBounds({
        std::max(8.0f, area.w - 92.0f),
        8.0f,
        84.0f,
        28.0f
    });

    textArea_.setBounds({
        12.0f,
        48.0f,
        std::max(0.0f, area.w - 24.0f),
        std::max(0.0f, area.h - 60.0f)
    });
  }

private:
  // The document outlives the editor.
  SonoreDsp& dsp_;

  // LookAndFeel must outlive the widgets using it.
  PatchNoteLook look_;

  gfx::Button themeButton_{"Light"};
  gfx::TextArea textArea_;
};

inline std::unique_ptr<gfx::AudioProcessorEditor>
SonoreDsp::createEditor(const gfx::EditorHost&) {
  return std::make_unique<PatchNoteEditor>(*this);
}

// Separate identity and plugin type for Instrument and FX.
static const sonore::PluginDescriptor kDesc = {
#if PATCHNOTE_FX
    "com.mlf.patchnote.fx",
    "PatchNote FX",
#else
    "com.mlf.patchnote",
    "PatchNote",
#endif
    "M.L.F.",
    "0.2.0",
    "A track-level note-taking utility for DAWs.",
    "",
#if PATCHNOTE_FX
    false,
#else
    true,
#endif
    nullptr, 0,
    nullptr, 0,
    "utility",
};

#include <sonore/formats.h>
