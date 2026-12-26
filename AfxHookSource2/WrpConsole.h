#pragma once

#include "../shared/AfxConsole.h"

#include "../deps/release/prop/cs2/sdk_src/public/tier1/convar.h"
#include "../deps/release/prop/cs2/sdk_src/public/icvar.h"

class CWrpCommandArgs :
	public advancedfx::ICommandArgs
{
public:
	CWrpCommandArgs(const SOURCESDK::CS2::CCommand &command)
		: m_Command(command)
	{

	}

	/// <comments> implements advancedfx::ICommandArgs </comments>
	virtual int ArgC() override
	{
		return m_Command.ArgC();
	}

	/// <comments> implements advancedfx::ICommandArgs </comments>
	virtual char const * ArgV(int i) override
	{
		return m_Command.Arg(i);
	}
private:
	const SOURCESDK::CS2::CCommand & m_Command;
};

class CWrpConCommandCallback
	: public SOURCESDK::CS2::ICommandCallback {
public:
    CWrpConCommandCallback(advancedfx::CommandCallback_t callback)
        : m_Callback(callback)
    {

    }

	virtual void CommandCallback(void * _unknown1_rdx_ptr, SOURCESDK::CS2::CCommand * pArgs) override {			
		CWrpCommandArgs args(*pArgs);
		m_Callback(&args);
	}

private:
    advancedfx::CommandCallback_t m_Callback;
};

class CWrpConCommandCompletionCallback final
	: public SOURCESDK::CS2::ICommandCompletionCallback {
public:
	CWrpConCommandCompletionCallback(advancedfx::CommandCompleteCallback_t callback)
		: m_Callback(callback)
	{
	}

	virtual int CommandCompletionCallback(const SOURCESDK::CS2::CCommand * pPartial, SOURCESDK::CS2::CUtlVector<SOURCESDK::CS2::CUtlString> * pOut) override;

private:
	advancedfx::CommandCompleteCallback_t m_Callback;
};

class CWrpAddCommand {
public:
	CWrpAddCommand(class SOURCESDK::CS2::CCmd * command);
};

class CWrpAddCommandCompleter {
public:
	CWrpAddCommandCompleter(const char * name, SOURCESDK::CS2::ICommandCompletionCallback * completer);
};

void WrpRegisterCommands();

#define CON_COMMAND( name, description ) \
   static void name(advancedfx::ICommandArgs * args); \
   static CWrpConCommandCallback name##_callback( name ); \
   static SOURCESDK::CS2::CCmd name##_command(#name, description, 0, &name##_callback); \
   static CWrpAddCommand name##_command_add(&name##_command); \
   static void name(advancedfx::ICommandArgs * args)

#define CON_COMMAND_COMPLETER( name ) \
   static void name##_complete(advancedfx::ICommandArgs * args, const std::string & rawLine, std::vector<std::string> & outSuggestions); \
   static CWrpConCommandCompletionCallback name##_completer_cb( name##_complete ); \
   static CWrpAddCommandCompleter name##_completer_add(#name, &name##_completer_cb); \
   static void name##_complete(advancedfx::ICommandArgs * args, const std::string & rawLine, std::vector<std::string> & outSuggestions)