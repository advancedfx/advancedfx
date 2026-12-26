#include "stdafx.h"
#include "RecordingSettings.h"
#include "StringTools.h"

#include <set>

namespace advancedfx {


// CRecordingSettings ///////////////////////////////////////////////////////

CRecordingSettings::CShared CRecordingSettings::m_Shared;

CRecordingSettings::CShared::CShared()
{
	CRecordingSettings * classicSettings = new CClassicRecordingSettings();
	m_NamedSettings.emplace(classicSettings->GetName(), classicSettings);

	m_DefaultSettings = new CDefaultRecordingSettings(classicSettings);
	m_DefaultSettings->AddRef();
	m_NamedSettings.emplace(m_DefaultSettings->GetName(), m_DefaultSettings);

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpeg", true, "-c:v libx264 -preset slow -crf 22 {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mp4");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegYuv420p", true, "-c:v libx264 -pix_fmt yuv420p -preset slow -crf 22 {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mp4");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegLosslessFast", true, "-c:v libx264rgb -preset ultrafast -crf 0 {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mp4");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegLosslessBest", true, "-c:v libx264rgb -preset veryslow -crf 0 {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mp4");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegRaw", true, "-c:v rawvideo {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.avi");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegHuffyuv", true, "-c:v huffyuv {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.avi");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres422Proxy", true, "-c:v prores_ks -profile:v 0 -pix_fmt yuv422p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres422LT", true, "-c:v prores_ks -profile:v 1 -pix_fmt yuv422p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres422", true, "-c:v prores_ks -profile:v 2 -pix_fmt yuv422p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres422HQ", true, "-c:v prores_ks -profile:v 3 -pix_fmt yuv422p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres4444", true, "-c:v prores_ks -profile:v 4 -pix_fmt yuv444p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres4444Alpha", true, "-c:v prores_ks -profile:v 4 -pix_fmt yuva444p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProres", true, "-c:v prores_ks -profile:v 4 -q:v 9 -pix_fmt yuv444p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CFfmpegRecordingSettings("afxFfmpegProresAlpha", true, "-c:v prores_ks -profile:v 4 -q:v 9 -pix_fmt yuva444p10le {QUOTE}{AFX_OUTPUT_FILE}{QUOTE}", "{STREAM_PATH}\\video.mov");
		m_NamedSettings.emplace(settings->GetName(), settings);
	}

	{
		CRecordingSettings * settings = new CSamplingRecordingSettings("afxSampler30", true, m_DefaultSettings, EasySamplerSettings::ESM_Trapezoid, 30.0f, 1.0f, 1.0f);
		m_NamedSettings.emplace(settings->GetName(), settings);
	}
}

CClassicRecordingSettings::CShared::~CShared()
{
	m_NamedSettings.clear();
	m_DefaultSettings->Release();
}

std::vector<std::string> CRecordingSettings::ListNames(bool removableOnly)
{
	std::vector<std::string> names;
	for (auto it = m_Shared.m_NamedSettings.begin(); it != m_Shared.m_NamedSettings.end(); ++it)
	{
		if (CRecordingSettings * s = it->second.Settings)
		{
			if (removableOnly && s->GetProtected()) continue;
			names.emplace_back(s->GetName());
		}
	}
	return names;
}

void CRecordingSettings::Console(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("print", arg1))
		{
			for (auto it = m_Shared.m_NamedSettings.begin(); it != m_Shared.m_NamedSettings.end(); ++it)
			{
				advancedfx::Message("%s%s\n", it->second.Settings->GetName(), it->second.Settings->GetProtected() ? " (protected)" : "");
			}
			return;
		}
		else if (0 == _stricmp("edit", arg1) && 3 <= argC)
		{
			const char * arg2 = args->ArgV(2);

			if (CRecordingSettings * setting = CRecordingSettings::GetByName(arg2))
			{
				CSubCommandArgs subArgs(args, 3);
				setting->Console_Edit(&subArgs);
			}
			else
			{
				advancedfx::Warning("AFXERROR: There is no recording setting named %s.\n", arg2);
			}
			return;
		}
		else if (0 == _stricmp("remove", arg1) && 3 <= argC)
		{
			const char * arg2 = args->ArgV(2);

			auto it = m_Shared.m_NamedSettings.find(arg2);

			if (it != m_Shared.m_NamedSettings.end())
			{
				if (it->second.Settings->GetProtected())
				{
					advancedfx::Warning("AFXERROR: Setting %s is protected and thus can not be deleted.\n", arg2);
				}
				else if (!m_Shared.DeleteIfUnrefrenced(it))
				{
					advancedfx::Warning("AFXERROR: Could not delete %s, because it has further references.\n", arg2);
				}
			}
			else
			{
				advancedfx::Warning("AFXERROR: There is no recording setting named %s.\n", arg2);
			}
			return;
		}
		else if (0 == _strcmpi("add", arg1))
		{
			if (5 == argC && 0 == _stricmp("ffmpeg", args->ArgV(2)))
			{
				const char * arg3 = args->ArgV(3);

				if (StringIBeginsWith(arg3, "afx"))
				{
					advancedfx::Warning("AFXERROR: Custom presets must not begin with \"afx\".\n");
				}
				else if (nullptr != GetByName(arg3))
				{
					advancedfx::Warning("AFXERROR: There is already a setting named %s\n", arg3);
				}
				else
				{
					CRecordingSettings * settings = new CFfmpegRecordingSettings(arg3, false, args->ArgV(4));
					m_Shared.m_NamedSettings.emplace(settings->GetName(), settings);
				}
				return;
			}
			else if (5 == argC && 0 == _stricmp("ffmpegEx", args->ArgV(2)))
			{
				const char * arg3 = args->ArgV(3);

				if (StringIBeginsWith(arg3, "afx"))
				{
					advancedfx::Warning("AFXERROR: Custom presets must not begin with \"afx\".\n");
				}
				else if (nullptr != GetByName(arg3))
				{
					advancedfx::Warning("AFXERROR: There is already a setting named %s\n", arg3);
				}
				else
				{
					CRecordingSettings * settings = new CFfmpegExRecordingSettings(arg3, false, args->ArgV(4));
					m_Shared.m_NamedSettings.emplace(settings->GetName(), settings);
				}
				return;
			}
			else if (4 == argC && 0 == _stricmp("sampler", args->ArgV(2)))
			{
				const char * arg3 = args->ArgV(3);

				if (StringIBeginsWith(arg3, "afx"))
				{
					advancedfx::Warning("AFXERROR: Custom presets must not begin with \"afx\".\n");
				}
				else if (nullptr != GetByName(arg3))
				{
					advancedfx::Warning("AFXERROR: There is already a setting named %s\n", arg3);
				}
				else
				{
					CRecordingSettings * settings = new CSamplingRecordingSettings(arg3, false, m_Shared.m_DefaultSettings, EasySamplerSettings::ESM_Trapezoid, 30.0f, 1.0f, 1.0f);
					m_Shared.m_NamedSettings.emplace(settings->GetName(), settings);
				}
				return;
			}
			else if (4 == argC && 0 == _stricmp("multi", args->ArgV(2)))
			{
				const char * arg3 = args->ArgV(3);

				if (StringIBeginsWith(arg3, "afx"))
				{
					advancedfx::Warning("AFXERROR: Custom presets must not begin with \"afx\".\n");
				}
				else if (nullptr != GetByName(arg3))
				{
					advancedfx::Warning("AFXERROR: There is already a setting named %s\n", arg3);
				}
				else
				{
					CRecordingSettings * settings = new CMultiRecordingSettings(arg3, false);
					m_Shared.m_NamedSettings.emplace(settings->GetName(), settings);
				}
				return;
			}
			else if (4 <= argC && 0 == _stricmp("interleave", args->ArgV(2)))
			{
				size_t inputCount = argC - 3;

				std::set<std::string> m_InputNames;

				for(size_t i = 0; i < inputCount; i++) {
					const char * argI = args->ArgV(3+i);
					if (StringIBeginsWith(argI, "afx"))
					{
						advancedfx::Warning("AFXERROR: Custom presets must not begin with \"afx\".\n");
						return;
					}
					else if (nullptr != GetByName(argI))
					{
						advancedfx::Warning("AFXERROR: There is already a setting named %s\n", argI);
						return;
					}
					if(!m_InputNames.emplace(argI).second){
						advancedfx::Warning("AFXERROR: There is already am input named %s, names must be unique\n", argI);
						return;
					}
				}

				auto it = m_InputNames.begin();

				CInterleaveRecordingSettings * settings = new CInterleaveRecordingSettings(it->c_str(), false, m_Shared.m_DefaultSettings, m_InputNames.size());
				m_Shared.m_NamedSettings.emplace(it->c_str(), settings);
				it++;

				size_t index = 0;
				while(it != m_InputNames.end()) {
					index++;
					m_Shared.m_NamedSettings.emplace(it->c_str(), new CInterleaveInputRecordingSettings(it->c_str(), false, settings, index));
					it++;
				}
				
				return;
			}

			advancedfx::Message(
				"%s add ffmpeg <name> \"<yourOptionsHere>\" - Adds an FFMPEG setting, <yourOptionsHere> are output options, use {QUOTE} for \", {AFX_OUTPUT_FILE} for the output file (edit path to change it), {AFX_STREAM_PATH} for the folder of the output file, {{ for {, }} for }. For an example see one of the afxFfmpeg* templates (edit them).\n"
				"%s add ffmpegEx <name> \"<yourOptionsHere>\" - Adds an extended FFMPEG setting, <yourOptionsHere> are output options, use {QUOTE} for \", {AFX_OUTPUT_FILE} for the output file (edit path to change it), {AFX_STREAM_PATH} for the folder of the output file, {{ for {, }} for }. Further variables: {FFMPEG_PATH} {PIXEL_FORMAT} {FRAMERATE} {WIDTH} {HEIGHT} - For an example see one of the afxFfmpeg* templates (edit them).\n"
				"%s add sampler <name> - Adds a sampler with 30 fps and default settings, edit it afterwards to change them.\n"
				"%s add multi <name> - Adds multi settings, edit it afterwards to add settings to it.\n"
				"%s add interleave <name> (<nameX>)* - Adds a video interleave setting, named <name>, which is also the first of multiple possible inputs, with optional further inputs with the given names, that are ordered in the order given. You can edit it afterwards to change the default output settings to s.th. else.\n"
				, arg0
				, arg0
				, arg0
				, arg0
				, arg0
			);
			return;
		}
	}

	advancedfx::Message(
		"%s print - List currently registered settings\n"
		"%s edit <name> - Edit setting.\n"
		"%s remove <name> - Remove setting.\n"
		"%s add [...] - Add a setting.\n"
		, arg0
		, arg0
		, arg0
		, arg0
	);
}


// Output path helpers //////////////////////////////////////////////////////

/// Expands path for the stream, except runtimeVariables, which are left for the output stream to expand.
static bool ExpandStreamOutputPath(const char * settingName, const IRecordStreamSettings & stream, const COutputPathSetting & path, unsigned runtimeVariables, std::wstring & outPath)
{
	std::wstring pathTemplate;
	if (!path.GetWide(pathTemplate))
	{
		advancedfx::Warning("AFXERROR: Could not convert \"%s\" from UTF8 to wide string.\n", path.Get().c_str());
		return false;
	}

	COutputPathValues values;
	stream.GetOutputPathValues(values);

	unsigned unset = 0;
	outPath = values.Expand(pathTemplate, runtimeVariables, &unset);

	if (unsigned missing = unset & ~runtimeVariables)
	{
		advancedfx::Warning("AFXWARNING: Recording setting %s: %s not available, using empty value instead.\n", settingName, OutputPathTemplate_GetVariableNames(missing).c_str());
	}

	return true;
}

static void AppendStreamOutputPathTemplate(const IRecordStreamSettings & stream, const COutputPathSetting & path, std::list<std::wstring>& outTemplates)
{
	std::wstring pathTemplate;
	if (!path.GetWide(pathTemplate)) return;

	COutputPathValues values;
	stream.GetOutputPathValues(values);

	outTemplates.push_back(values.Expand(pathTemplate, OutputPathVariable_All));
}

// CClassicRecordingSettings ////////////////////////////////////////////////

void CClassicRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("path", arg1))
		{
			CSubCommandArgs subArgs(args, 2);
			m_Path.Console(&subArgs, "Output path of the images.");
			return;
		}
	}

	advancedfx::Message("%s (type classic) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s path [...] - Output path of the images.\n"
		, arg0
	);
	advancedfx::Message("The other classic settings are controlled through mirv_streams settings.\n");
}

advancedfx::COutVideoStreamCreator * CClassicRecordingSettings::CreateOutVideoStreamCreator(const IRecordStreamSettings & streams, const IRecordStreamSettings& stream, float frameRate)
{
	std::wstring capturePathTemplate;
	if (ExpandStreamOutputPath(m_Name.c_str(), stream, m_Path, OutputPathVariable_SequenceNr | OutputPathVariable_Ext, capturePathTemplate))
	{
		advancedfx::StreamCaptureType captureType = stream.GetCaptureType();

		auto result = new advancedfx::CClassicRecordingSettingsCreator(capturePathTemplate, (captureType == advancedfx::StreamCaptureType::Depth24ZIP || captureType == advancedfx::StreamCaptureType::DepthFZIP), streams.GetFormatBmpNotTga());
		result->AddRef();
		return result;
	}

	return nullptr;
}

void CClassicRecordingSettings::GetOutputPathTemplates(const IRecordStreamSettings& stream, std::list<std::wstring>& outTemplates) const
{
	AppendStreamOutputPathTemplate(stream, m_Path, outTemplates);
}

// CFfmpegRecordingSettings ////////////////////////////////////////////////

void CFfmpegRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("options", arg1))
		{
			if (3 <= argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				m_FfmpegOptions = "";
				for(int i = 2; i < argC; i++) {
					if(2 < i ) m_FfmpegOptions += " ";
					m_FfmpegOptions += args->ArgV(i);
				}
				return;
			}

			advancedfx::Message(
				"%s options \"<yourOptionsHere>\" - Set output options, use {QUOTE} for \", {AFX_OUTPUT_FILE} for the output file (see path), {AFX_STREAM_PATH} for the folder of the output file, {{ for {, }} for }.\n"
				"Current value: \"%s\"\n"
				, arg0
				, m_FfmpegOptions.c_str()
			);
			return;
		}
		else if (0 == _stricmp("options+", arg1))
		{
			if (3 <= argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				for(int i = 2; i < argC; i++) {
					if(2 < i ) m_FfmpegOptions += " ";
					m_FfmpegOptions += args->ArgV(i);
				}
				return;
			}

			advancedfx::Message(
				"%s options+ \"<yourOptionsHere>\" - Append to options).\n"
				, arg0
			);
			return;
		}
		else if (0 == _stricmp("path", arg1))
		{
			CSubCommandArgs subArgs(args, 2);
			m_Path.Console(&subArgs, "Output file ({AFX_OUTPUT_FILE} in options).");
			return;
		}
	}

	advancedfx::Message("%s (type ffmpeg) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s options [...] - FFMPEG options.\n"
		"%s options+ [...] - Append to FFMPEG options.\n"
		"%s path [...] - Output file.\n"
		, arg0
		, arg0
		, arg0
	);
}

advancedfx::COutVideoStreamCreator* CFfmpegRecordingSettings::CreateOutVideoStreamCreator(const IRecordStreamSettings & streams, const IRecordStreamSettings& stream, float frameRate)
{
	std::wstring wideOptions;
	if (UTF8StringToWideString(m_FfmpegOptions.c_str(), wideOptions))
	{
		std::wstring outputFile;
		if (ExpandStreamOutputPath(m_Name.c_str(), stream, m_Path, OutputPathVariable_None, outputFile)) {
			auto result = new advancedfx::CFfmpegRecordingSettingsCreator(outputFile, std::wstring(L"{QUOTE}{FFMPEG_PATH}{QUOTE} -f rawvideo -pixel_format {PIXEL_FORMAT} -loglevel repeat+level+warning -framerate {FRAMERATE} -video_size {WIDTH}x{HEIGHT} -i pipe:0 -vf setsar=sar=1/1 ").append(wideOptions), frameRate);
			result->AddRef();
			return result;
		}
	}
	else
	{
		advancedfx::Warning("AFXERROR: Could not convert \"%s\" from UTF8 to wide string.\n", m_FfmpegOptions.c_str());
	}

	return nullptr;
}

void CFfmpegRecordingSettings::GetOutputPathTemplates(const IRecordStreamSettings& stream, std::list<std::wstring>& outTemplates) const
{
	AppendStreamOutputPathTemplate(stream, m_Path, outTemplates);
}



// CFfmpegRecordingSettings ////////////////////////////////////////////////

void CFfmpegExRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("options", arg1))
		{
			if (3 <= argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				m_FfmpegOptions = "";
				for(int i = 2; i < argC; i++) {
					if(2 < i ) m_FfmpegOptions += " ";
					m_FfmpegOptions += args->ArgV(i);
				}
				return;
			}

			advancedfx::Message(
				"%s options \"<yourOptionsHere>\" - Set output options use {QUOTE} for \", {AFX_OUTPUT_FILE} for the output file (see path), {AFX_STREAM_PATH} for the folder of the output file, {{ for {, }} for }. Further variables: {FFMPEG_PATH} {PIXEL_FORMAT} {FRAMERATE} {WIDTH} {HEIGHT}\n"
				"Current value: \"%s\"\n"
				, arg0
				, m_FfmpegOptions.c_str()
			);
			return;
		}
		else if (0 == _stricmp("options+", arg1))
		{
			if (3 <= argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				for(int i = 2; i < argC; i++) {
					if(2 < i ) m_FfmpegOptions += " ";
					m_FfmpegOptions += args->ArgV(i);
				}
				return;
			}

			advancedfx::Message(
				"%s options+ \"<yourOptionsHere>\" - Append to options.\n"
				, arg0
			);
			return;
		}
		else if (0 == _stricmp("path", arg1))
		{
			CSubCommandArgs subArgs(args, 2);
			m_Path.Console(&subArgs, "Output file ({AFX_OUTPUT_FILE} in options).");
			return;
		}
	}

	advancedfx::Message("%s (type ffmpegEx) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s options [...] - FFMPEG options.\n"
		"%s options+ [...] - Append FFMPEG options.\n"
		"%s path [...] - Output file.\n"
		, arg0
		, arg0
		, arg0
	);
}

advancedfx::COutVideoStreamCreator* CFfmpegExRecordingSettings::CreateOutVideoStreamCreator(const IRecordStreamSettings & streams, const IRecordStreamSettings& stream, float frameRate)
{
	std::wstring wideOptions;
	if (UTF8StringToWideString(m_FfmpegOptions.c_str(), wideOptions))
	{
		std::wstring outputFile;
		if (ExpandStreamOutputPath(m_Name.c_str(), stream, m_Path, OutputPathVariable_None, outputFile)) {
			auto result = new advancedfx::CFfmpegRecordingSettingsCreator(outputFile, wideOptions, frameRate);
			result->AddRef();
			return result;
		}
	}
	else
	{
		advancedfx::Warning("AFXERROR: Could not convert \"%s\" from UTF8 to wide string.\n", m_FfmpegOptions.c_str());
	}

	return nullptr;
}

void CFfmpegExRecordingSettings::GetOutputPathTemplates(const IRecordStreamSettings& stream, std::list<std::wstring>& outTemplates) const
{
	AppendStreamOutputPathTemplate(stream, m_Path, outTemplates);
}


// CDefaultRecordingSettings ////////////////////////////////////////////////

void CDefaultRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("settings", arg1))
		{
			if (3 == argC)
			{
				CRecordingSettings * settings = CRecordingSettings::GetByName(args->ArgV(2));

				if (nullptr == settings)
				{
					advancedfx::Warning("AFXERROR: There is no setting named %s.\n", args->ArgV(2));
				}
				else if(settings->InheritsFrom(this))
				{
					advancedfx::Warning("AFXERROR: Can not assign a setting that depends on this setting.\n");
				}
				else
				{
					if (m_DefaultSettings) m_DefaultSettings->Release();
					m_DefaultSettings = settings;
					if (m_DefaultSettings) m_DefaultSettings->AddRef();
				}

				return;
			}

			advancedfx::Message(
				"%s settings <settingsName> - Use settings with name <settingsName> as default settings.\n"
				"Current value: \"%s\"\n"
				, arg0
				, m_DefaultSettings ? m_DefaultSettings->GetName() : "[null]"
			);
			return;
		}
	}

	advancedfx::Message("%s (type default) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s settings [...] - Set default settings.\n"
		, arg0
	);
}

// CMultiRecordingSettings //////////////////////////////////////////////////


void CMultiRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("add", arg1))
		{
			if (3 == argC)
			{
				CRecordingSettings * settings = CRecordingSettings::GetByName(args->ArgV(2));

				if (nullptr == settings)
				{
					advancedfx::Warning("AFXERROR: There is no setting named %s.\n", args->ArgV(2));
				}
				else if (settings->InheritsFrom(this))
				{
					advancedfx::Warning("AFXERROR: Can not assign a setting that depends on this setting.\n");
				}
				else
				{
					if (settings) settings->AddRef();
					m_Settings.push_back(settings);
				}

				return;
			}

			advancedfx::Message(
				"%s add <settingsName> - Add settings with name <settingsName>.\n"
				, arg0
			);
			return;
		}
		else if (0 == _stricmp("remove", arg1))
		{
			if (3 == argC)
			{
				CRecordingSettings * settings = CRecordingSettings::GetByName(args->ArgV(2));

				if (nullptr == settings)
				{
					advancedfx::Warning("AFXERROR: There is no setting named %s.\n", args->ArgV(2));
				}
				else
				{
					for (auto it = m_Settings.begin(); it != m_Settings.end(); )
					{
						CRecordingSettings * itSettings = *it;
						if (itSettings == settings)
						{
							it = m_Settings.erase(it);
							itSettings->Release();
						}
						else
						{
							++it;
						}
					}
				}

				return;
			}

			advancedfx::Message(
				"%s remove <settingsName> - Remove settings with name <settingsName>.\n"
				, arg0
			);
			return;
		}
		else if (0 == _stricmp("print", arg1))
		{
			int idx = 0;
			for (auto it = m_Settings.begin(); it != m_Settings.end(); ++it)
			{
				CRecordingSettings * itSettings = *it;
				advancedfx::Message("%i: %s\n", idx, itSettings ? itSettings->GetName() : "[null]");
				++idx;
			}
			if (0 == idx) advancedfx::Message("[empty]\n");
			return;
		}
		else if (0 == _stricmp("path", arg1))
		{
			CSubCommandArgs subArgs(args, 2);
			m_Path.Console(&subArgs, "Output folder for each of the settings, this is {STREAM_PATH} for them.");
			return;
		}
	}

	advancedfx::Message("%s (type multi) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s add <settingsName> - Add settings.\n"
		"%s remove <settingsName> - Remove settings.\n"
		"%s print <settingsName> - List settings.\n"
		"%s path [...] - Output folder ({STREAM_PATH}) for each of the settings.\n"
		, arg0
		, arg0
		, arg0
		, arg0
	);
}

std::wstring CMultiRecordingSettings::GetChildStreamPathTemplate(const IRecordStreamSettings& stream, const CRecordingSettings * child) const
{
	std::wstring pathTemplate;
	std::wstring childName;
	if (!m_Path.GetWide(pathTemplate) || !UTF8StringToWideString(child->GetName(), childName))
	{
		advancedfx::Warning("AFXERROR: Could not convert \"%s\" or \"%s\" from UTF8 to wide string.\n", m_Path.Get().c_str(), child->GetName());
		return std::wstring();
	}

	COutputPathValues values;
	stream.GetOutputPathValues(values);
	values.SetString(OutputPathVariable_SettingName, childName);

	// Keep what is not known yet, the child setting will expand it.
	return values.Expand(pathTemplate, OutputPathVariable_All);
}

advancedfx::COutVideoStreamCreator* CMultiRecordingSettings::CreateOutVideoStreamCreator(const IRecordStreamSettings & streams, const IRecordStreamSettings& stream, float fps)
{
	std::list<advancedfx::COutVideoStreamCreator*> outVideoStreams;

	for (auto it = m_Settings.begin(); it != m_Settings.end(); ++it)
	{
		if (CRecordingSettings * setting = *it)
		{
			CChildStreamSettings childStream(stream, GetChildStreamPathTemplate(stream, setting));

			advancedfx::COutVideoStreamCreator* item = setting->CreateOutVideoStreamCreator(streams, childStream, fps);
			outVideoStreams.push_back(item);
		}
	}

	auto result = new CMyOutVideoStreamCreator(std::move(outVideoStreams));
	result->AddRef();
	return result;
}

void CMultiRecordingSettings::GetOutputPathTemplates(const IRecordStreamSettings& stream, std::list<std::wstring>& outTemplates) const
{
	for (auto it = m_Settings.begin(); it != m_Settings.end(); ++it)
	{
		if (CRecordingSettings * setting = *it)
		{
			CChildStreamSettings childStream(stream, GetChildStreamPathTemplate(stream, setting));

			setting->GetOutputPathTemplates(childStream, outTemplates);
		}
	}
}

// CSamplingRecordingSettings ///////////////////////////////////////////////



advancedfx::COutVideoStreamCreator* CSamplingRecordingSettings::CreateOutVideoStreamCreator(const IRecordStreamSettings & streams, const IRecordStreamSettings& stream, float frameRate)
{
	if (m_OutputSettings)
	{
		if (advancedfx::COutVideoStreamCreator* outVideoStreamCreator = m_OutputSettings->CreateOutVideoStreamCreator(streams, stream, m_OutFps))
		{
			auto result = new advancedfx::CSamplingRecordingSettingsCreator(outVideoStreamCreator, frameRate, m_Method, m_OutFps ? 1.0 / m_OutFps : 0.0, m_Exposure, m_FrameStrength, streams.GetImageBufferPool());
			result->AddRef();
			return result;
		}
	}

	return nullptr;
}

void CSamplingRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("settings", arg1))
		{
			if (3 == argC)
			{
				CRecordingSettings * settings = CRecordingSettings::GetByName(args->ArgV(2));

				if (nullptr == settings)
				{
					advancedfx::Warning("AFXERROR: There is no setting named %s.\n", args->ArgV(2));
				}
				else if (settings->InheritsFrom(this))
				{
					advancedfx::Warning("AFXERROR: Can not assign a setting that depends on this setting.\n");
				}
				else
				{
					if (m_OutputSettings) m_OutputSettings->Release();
					m_OutputSettings = settings;
					if (m_OutputSettings) m_OutputSettings->AddRef();
				}

				return;
			}

			advancedfx::Message(
				"%s settings <settingsName> - Use settings with name <settingsName> as output settings.\n"
				"Current value: \"%s\"\n"
				, arg0
				, m_OutputSettings ? m_OutputSettings->GetName() : "[null]"
			);
			return;
		}
		else if (0 == _stricmp("fps", arg1))
		{
			if (3 == argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				m_OutFps = (float)atof(args->ArgV(2));
				return;
			}

			advancedfx::Message(
				"%s fps <fValue> - Output FPS, has to be greater than 0.\n"
				"Current value: %f\n"
				, arg0
				, m_OutFps
			);
			return;
		}
		else if (0 == _stricmp("method", arg1))
		{
			if (3 == argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				const char * arg2 = args->ArgV(2);

				if (0 == _stricmp(arg2, "rectangle"))
				{
					m_Method = EasySamplerSettings::ESM_Rectangle;
				}
				else if (0 == _stricmp(arg2, "trapezoid"))
				{
					m_Method = EasySamplerSettings::ESM_Trapezoid;
				}
				else
				{
					advancedfx::Warning("AFXERROR: Invalid value.\n");
				}

				return;
			}

			const char * curMethod = "[n/a]";

			switch (m_Method)
			{
			case EasySamplerSettings::ESM_Rectangle:
				curMethod = "rectangle";
				break;
			case EasySamplerSettings::ESM_Trapezoid:
				curMethod = "trapezoid";
				break;
			};

			advancedfx::Message(
				"%s method rectangle|trapezoid.\n"
				"Current value: %s\n"
				, arg0
				, curMethod
			);
			return;
		}
		else if (0 == _stricmp("exposure", arg1))
		{
			if (3 == argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				m_Exposure = atof(args->ArgV(2));
				return;
			}

			advancedfx::Message(
				"%s exposure <fValue>.\n"
				"Current value: %f\n"
				, arg0
				, m_Exposure
			);
			return;
		}
		else if (0 == _stricmp("strength", arg1))
		{
			if (3 == argC)
			{
				if (m_Protected)
				{
					advancedfx::Warning("This setting is protected and can not be changed.\n");
					return;
				}

				m_FrameStrength = (float)atof(args->ArgV(2));
				return;
			}

			advancedfx::Message(
				"%s strength <fValue>.\n"
				"Current value: %f\n"
				, arg0
				, m_FrameStrength
			);
			return;
		}
	}

	advancedfx::Message("%s (type sampling) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s settings [...] - Output settings.\n"
		"%s fps [...] - Output fps.\n"
		"%s method [...] - Sampling method (default: trapezoid).\n"
		"%s exposure [...] - Frame exposure (0.0 (0\xc2\xb0 shutter angle) - 1.0 (360\xc2\xb0 shutter angle), default: 1.0).\n"
		"%s strength [...] - Frame strength (0.0 (max cross-frame blur) - 1.0 (no cross-frame blur), default: 1.0).\n"
		, arg0
		, arg0
		, arg0
		, arg0
		, arg0
	);
}


// CInterleaveInputRecordingSettings ///////////////////////////////////////////

CInterleaveInputRecordingSettings::CInterleaveInputRecordingSettings(const char * name, bool bProtected, CInterleaveRecordingSettings * pMainInterleaveInput, int index)
	: CRecordingSettings(name, bProtected)
	, m_pMainInterleaveInput(pMainInterleaveInput)
	, m_Index(index)
{
	m_pMainInterleaveInput->AddRef();
}

void CInterleaveInputRecordingSettings::Console_Edit(ICommandArgs * args) {
	advancedfx::Message("%s (type interleave-other-input) has no options.\n", m_Name.c_str());
}

class advancedfx::COutVideoStreamCreator* CInterleaveInputRecordingSettings::CreateOutVideoStreamCreator(const IRecordStreamSettings & streams, const IRecordStreamSettings& stream, float fps)
{
	return m_pMainInterleaveInput->InputCreateOutVideoStreamCreator(streams, stream, fps, m_Index);
}

bool CInterleaveInputRecordingSettings::InheritsFrom(CRecordingSettings * setting) const
{
	if (CRecordingSettings::InheritsFrom(setting)) return true;

	if (m_pMainInterleaveInput) if (m_pMainInterleaveInput->InheritsFrom(setting)) return true;

	return false;
}	

CInterleaveInputRecordingSettings::~CInterleaveInputRecordingSettings()
{
	m_pMainInterleaveInput->Release();
}

// CInterleaveRecordingSettings ////////////////////////////////////////////////

void CInterleaveRecordingSettings::Console_Edit(ICommandArgs * args)
{
	int argC = args->ArgC();
	const char * arg0 = args->ArgV(0);

	if (2 <= argC)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("settings", arg1))
		{
			if (3 == argC)
			{
				CRecordingSettings * settings = CRecordingSettings::GetByName(args->ArgV(2));

				if (nullptr == settings)
				{
					advancedfx::Warning("AFXERROR: There is no setting named %s.\n", args->ArgV(2));
				}
				else if (settings->InheritsFrom(this))
				{
					advancedfx::Warning("AFXERROR: Can not assign a setting that depends on this setting.\n");
				}
				else
				{
					if (m_OutputSettings) m_OutputSettings->Release();
					m_OutputSettings = settings;
					if (m_OutputSettings) m_OutputSettings->AddRef();
				}

				return;
			}

			advancedfx::Message(
				"%s settings <settingsName> - Use settings with name <settingsName> as output settings.\n"
				"Current value: \"%s\"\n"
				, arg0
				, m_OutputSettings ? m_OutputSettings->GetName() : "[null]"
			);
			return;
		}
	}

	advancedfx::Message("%s (type interleave) recording setting options:\n", m_Name.c_str());
	advancedfx::Message(
		"%s settings [...] - Output settings.\n"
		, arg0
	);
}



} // namespace advancedfx
