#include "stdafx.h"

#include "AfxConsole.h"

#include <cctype>
#include <cstring>
#include <sstream>

namespace advancedfx {


void Printf_Null(const char* fmt, ...)
{

}


void DevPrintf_Null(int, const char* fmt, ...)
{

}

Con_Printf_t Message = Printf_Null;
Con_Printf_t Warning = Printf_Null;

Con_DevPrintf_t DevMessage = DevPrintf_Null;
Con_DevPrintf_t DevWarning = DevPrintf_Null;


// CSubCommandArgs /////////////////////////////////////////////////////////////

CSubCommandArgs::CSubCommandArgs(ICommandArgs* commandArgs, int offset)
	: m_Offset(offset)
	, m_CommandArgs(commandArgs)
{
	std::ostringstream oss;

	for (int i = 0; i < m_Offset; ++i)
	{
		if (0 < i)
			oss << " ";
		oss << m_CommandArgs->ArgV(i);
	}

	m_Prefix = oss.str();
}

int CSubCommandArgs::ArgC()
{
	return m_CommandArgs->ArgC() - m_Offset + 1;
}

char const* CSubCommandArgs::ArgV(int i)
{
	if (0 == i)
	{
		return m_Prefix.c_str();
	}

	return m_CommandArgs->ArgV(i + m_Offset - 1);
}

// Command autocompletion //////////////////////////////////////////////////////

bool EndsInsideUnclosedQuote(const std::string& line)
{
	bool inQuote = false;
	for (char c : line)
	{
		if (c == '"') inQuote = !inQuote;
	}
	return inQuote;
}

std::string QuoteTokenIfNeeded(const std::string& token)
{
	if (token.empty()) return "\"\"";
	if (token.find_first_of(" \t\r\n;\"") == std::string::npos) return token;
	std::string out;
	out.reserve(token.size() + 2);
	out.push_back('"');
	for (char c : token)
	{
		if (c != '"') out.push_back(c);
	}
	out.push_back('"');
	return out;
}

CompletionContext ParseCompletionContext(ICommandArgs* args, const std::string& rawLine)
{
	CompletionContext ctx;
	if (!args) return ctx;
	const int argc = args->ArgC();
	if (argc <= 0) return ctx;

	const bool trailingSpace = !rawLine.empty() &&
		!EndsInsideUnclosedQuote(rawLine) &&
		std::isspace(static_cast<unsigned char>(rawLine.back()));
	if (trailingSpace)
	{
		ctx.ActiveArg = argc;
		ctx.Prefix.clear();
	}
	else
	{
		ctx.ActiveArg = argc - 1;
		const char* v = args->ArgV(ctx.ActiveArg);
		ctx.Prefix = v ? v : "";
	}

	for (int i = 0; i < ctx.ActiveArg && i < argc; ++i)
	{
		if (!ctx.CmdPrefix.empty()) ctx.CmdPrefix.push_back(' ');
		const char* v = args->ArgV(i);
		ctx.CmdPrefix += QuoteTokenIfNeeded(v ? v : "");
	}
	if (!ctx.CmdPrefix.empty()) ctx.CmdPrefix.push_back(' ');
	return ctx;
}

void SuggestCandidates(const CompletionContext& ctx, int targetArgIdx,
	const std::vector<std::string>& candidates,
	std::vector<std::string>& outSuggestions)
{
	if (ctx.ActiveArg != targetArgIdx || targetArgIdx < 1) return;

	auto ieq = [](const std::string& a, const std::string& b) {
		return a.size() == b.size() && _stricmp(a.c_str(), b.c_str()) == 0;
	};
	auto istarts = [](const std::string& s, const std::string& pfx) {
		return s.size() >= pfx.size() && _strnicmp(s.c_str(), pfx.c_str(), pfx.size()) == 0;
	};
	auto icontains = [](const std::string& hay, const std::string& needle) {
		if (needle.empty()) return true;
		if (needle.size() > hay.size()) return false;
		for (size_t i = 0; i + needle.size() <= hay.size(); ++i)
		{
			if (_strnicmp(hay.c_str() + i, needle.c_str(), needle.size()) == 0) return true;
		}
		return false;
	};

	auto addUnique = [&](const std::string& cand) {
		if (outSuggestions.size() >= kMaxAutoCompleteResults) return;
		std::string full = ctx.CmdPrefix + QuoteTokenIfNeeded(cand);
		for (const auto& existing : outSuggestions)
		{
			if (ieq(existing, full)) return;
		}
		outSuggestions.push_back(std::move(full));
	};

	for (const auto& cand : candidates)
	{
		if (ctx.Prefix.empty() || istarts(cand, ctx.Prefix)) addUnique(cand);
	}
	if (!ctx.Prefix.empty())
	{
		for (const auto& cand : candidates)
		{
			if (!istarts(cand, ctx.Prefix) && icontains(cand, ctx.Prefix)) addUnique(cand);
		}
	}
}


} // namespace advancedfx {