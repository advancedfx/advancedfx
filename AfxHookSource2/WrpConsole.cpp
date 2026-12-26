#include "WrpConsole.h"

#include <algorithm>
#include <cctype>
#include <list>
#include <map>
#include <string>

bool g_bComandsRegisterred = false;

static std::string ToLowerAscii(const char * s) {
    std::string out(s ? s : "");
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return out;
}

std::list<class SOURCESDK::CS2::CCmd *> & GetCommands() {
    static std::list<class SOURCESDK::CS2::CCmd *> m_Commands;
    return m_Commands;
}

std::map<std::string, SOURCESDK::CS2::ICommandCompletionCallback *> & GetCompleters() {
    static std::map<std::string, SOURCESDK::CS2::ICommandCompletionCallback *> m_Completers;
    return m_Completers;
}

static void AttachCompleter(SOURCESDK::CS2::CCmd * command) {
    if (!command) return;
    auto & completers = GetCompleters();
    auto it = completers.find(ToLowerAscii(command->GetName()));
    if (it != completers.end()) {
        command->SetCompletionCallback(it->second);
    }
}

CWrpAddCommand::CWrpAddCommand(class SOURCESDK::CS2::CCmd * command) {
    GetCommands().emplace_back(command);
    if(SOURCESDK::CS2::g_pCVar) {
        AttachCompleter(command);
        SOURCESDK::CS2::g_pCVar->RegisterConCommand(command);
    }
}

CWrpAddCommandCompleter::CWrpAddCommandCompleter(const char * name, SOURCESDK::CS2::ICommandCompletionCallback * completer) {
    if (name && completer) {
        GetCompleters()[ToLowerAscii(name)] = completer;
    }
}

int CWrpConCommandCompletionCallback::CommandCompletionCallback(const SOURCESDK::CS2::CCommand * pPartial, SOURCESDK::CS2::CUtlVector<SOURCESDK::CS2::CUtlString> * pOut) {
    if (!pOut) return 0;
    const int existing = pOut->Count();
    if (existing < 0) return 0;
    if (!pPartial || !m_Callback || (size_t)existing >= advancedfx::kMaxAutoCompleteResults) return existing;

    try {
        std::string rawLine;
        const char * cmdStr = pPartial->GetCommandString();
        if (cmdStr && cmdStr[0]) {
            rawLine = cmdStr;
        } else {
            const int argc = pPartial->ArgC();
            for (int i = 0; i < argc; ++i) {
                if (i > 0) rawLine.push_back(' ');
                const char * arg = pPartial->Arg(i);
                if (arg) rawLine += arg;
            }
        }

        CWrpCommandArgs args(*pPartial);
        std::vector<std::string> suggestions;
        m_Callback(&args, rawLine, suggestions);

        const size_t remaining = advancedfx::kMaxAutoCompleteResults - (size_t)existing;
        const size_t toAdd = suggestions.size() < remaining ? suggestions.size() : remaining;
        for (size_t i = 0; i < toAdd; ++i) {
            int idx = pOut->AddToTail();
            pOut->Element(idx).Set(suggestions[i].c_str());
        }
    } catch (...) {
    }

    return pOut->Count();
}

void WrpRegisterCommands() {
    if(g_bComandsRegisterred) return;

    if(g_bComandsRegisterred = (nullptr != SOURCESDK::CS2::g_pCVar)) {
        for(auto it =  GetCommands().begin(); it !=  GetCommands().end(); it++) {
            AttachCompleter(*it);
            SOURCESDK::CS2::g_pCVar->RegisterConCommand(*it);
        }
    }
}
