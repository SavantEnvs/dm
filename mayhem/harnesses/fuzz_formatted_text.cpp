// Discord message markdown (other users' message content): FormattedText::SetMessage
// (tokenizer, boost::regex link/mention detection, block splitting) then Layout/GetExtent/Draw.
// Byte 0 picks the default style, byte 1 the layout width; the rest is the message text.
#include <cstdint>
#include <cstddef>
#include <string>
#include "text/FormattedText.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	if (size < 2)
		return -1;
	int style = (data[0] & 1) ? WORD_HEADER1 : 0;
	int width = 40 + data[1] * 4;
	std::string msg((const char*)data + 2, size - 2);

	FormattedText ft;
	ft.SetAllowBiggerText((data[0] & 2) != 0);
	ft.SetDefaultStyle(style);
	ft.SetMessage(msg);
	ft.Layout(nullptr, Rect(0, 0, width, 100000));
	ft.GetExtent();
	ft.Draw(nullptr);
	return 0;
}
