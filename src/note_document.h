#pragma once

#include <string>
#include <utility>

class NoteDocument
{
public:

    void setText(std::string text)
    {
        text_ = std::move(text);
    }

    const std::string& text() const noexcept
    {
        return text_;
    }

    bool empty() const noexcept
    {
        return text_.empty();
    }

    void clear() noexcept
    {
        text_.clear();
    }

private:

    std::string text_;
};
