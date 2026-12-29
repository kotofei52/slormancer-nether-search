// Nether Search+ — an Aurie module for The Slormancer (needs SlormAPI 2.x).
//  * remembers the Netherworld / Expeditions search text and restores it when the window is opened again
//  * draws a bright marker (teal glow + gold ring) on the map nodes that match the search
//  * Ctrl+F opens / focuses the search bar in the Expeditions window

#include <YYToolkit/YYTK_Shared.hpp>
#include <SlormAPI/SlormAPI_Interface.hpp>
#include <SlormAPI/Json.hpp>
#include <algorithm>
#include <cstdio>
#include <optional>
#include <string>
#include <vector>

using namespace Aurie;
using namespace YYTK;

static constexpr const char* MOD_NAME = "Nether Search+";
static constexpr const char* MOD_VERSION = "1.0.0";
static constexpr const char* MOD_AUTHOR = "kotofei52";
static constexpr const char* UI_OBJ = "obj_ui_next_gen";
static constexpr const char* MENU = "launcher";

static YYTKInterface* g_Yytk = nullptr;
static SlormAPIInterface* g_Api = nullptr;
static bool g_Registered = false;

// Settings (Options > Mods).
static bool g_Remember = true;
static bool g_Ring = true;
static bool g_Hotkey = true;

// State.
static std::string g_Saved;          // remembered search text
static bool g_WasOpen = false;       // launcher window was open at the previous slow tick
static bool g_Restoring = false;
static bool g_MenuLauncher = false;  // menu_show == "launcher" (for the per-frame hotkey check)
static bool g_SearchOpen = false;
static bool g_OverlayOn = false;
static std::string g_OverlaySig;
static ULONGLONG g_NextSlow = 0;

struct Node { double x, y, w, h; int idx; };

template <typename... Args>
static void Log(const char* Fmt, Args... A)
{
	char buf[2048];
	snprintf(buf, sizeof(buf), Fmt, A...);
	DbgPrintEx(LOG_SEVERITY_INFO, "[NetherSearch] %s", buf);
}

static sj::Json Cmd(const char* Name)
{
	sj::Json j = sj::Json::Object();
	j.Add("cmd", Name);
	return j;
}

static std::optional<sj::Json> Request(const sj::Json& Command)
{
	if (!g_Api) return std::nullopt;
	const char* reply = g_Api->Request(sj::Dump(Command).c_str());
	try
	{
		sj::Json parsed = sj::Parse(reply ? reply : "");
		if (!parsed.GetBool("ok", false))
		{
			Log("%s failed: %s", Command.GetStr("cmd").c_str(), parsed.GetStr("error", "no reply").c_str());
			return std::nullopt;
		}
		const sj::Json* result = parsed.Find("result");
		return result ? *result : sj::Json();
	}
	catch (const std::exception& e)
	{
		Log("%s: bad reply: %s", Command.GetStr("cmd").c_str(), e.what());
		return std::nullopt;
	}
}

static sj::Json GetVar(const char* Path, int Depth = 0, const char* Root = UI_OBJ)
{
	sj::Json c = Cmd("get");
	c.Add("path", Path);
	c.Add("root", Root);
	c.Add("depth", Depth);
	std::optional<sj::Json> r = Request(c);
	return r ? *r : sj::Json();
}

static bool SetVar(const char* Path, sj::Json Value, const char* Root = UI_OBJ)
{
	sj::Json c = Cmd("set");
	c.Add("path", Path);
	c.Add("root", Root);
	c.Add("value", std::move(Value));
	return Request(c).has_value();
}

static void CallScript(const char* Fn)
{
	sj::Json c = Cmd("call");
	c.Add("fn", Fn);
	c.Add("self", UI_OBJ);
	Request(c);
}

static void StoreSaved()
{
	sj::Json val = sj::Json::Object();
	val.Add("search", g_Saved);
	sj::Json c = Cmd("mod_data");
	c.Add("mod", MOD_NAME);
	c.Add("value", std::move(val));
	Request(c);
}

// Length in GML characters (UTF-8 code points): the search bar caret (search_bar_edit) is an index into the text.
static double TextLength(const std::string& Text)
{
	double n = 0;
	for (unsigned char c : Text)
		if ((c & 0xC0) != 0x80) n += 1;
	return n;
}

// Puts the search text into the open launcher window and opens the search bar for it, caret at the end of the text.
static void Restore(const std::string& Text)
{
	g_Restoring = true;
	CallScript("scr_menu_search_open");
	SetVar("search_bar_str", Text);
	CallScript("scr_menu_search_create_list");
	SetVar("search_bar_edit", TextLength(Text));   // caret at the end, ready to append / backspace
	SetVar("rebake_menu", true);
	g_Restoring = false;
}

static sj::Json AssetArg(const char* Name)
{
	sj::Json j = sj::Json::Object();
	j.Add("$asset", Name);
	return j;
}

static sj::Json DrawSprite(const char* Asset, int Frame, double X, double Y, double XScale, double YScale, int Color, double Alpha)
{
	sj::Json args = sj::Json::Array();
	args.Push(AssetArg(Asset));
	args.Push(Frame);
	args.Push(X); args.Push(Y);
	args.Push(XScale); args.Push(YScale);
	args.Push(0);
	args.Push(Color);
	args.Push(Alpha);
	sj::Json c = sj::Json::Object();
	c.Add("fn", "draw_sprite_ext");
	c.Add("args", std::move(args));
	return c;
}

static void ClearOverlay()
{
	sj::Json c = Cmd("overlay");
	c.Add("owner", "NetherSearch");
	c.Add("calls", sj::Json::Array());
	Request(c);
	g_OverlayOn = false;
}

static void SendOverlay(const std::vector<Node>& Nodes)
{
	sj::Json calls = sj::Json::Array();
	for (const Node& n : Nodes)
	{
		const double cx = n.x + n.w * 0.5, cy = n.y + n.h * 0.5;
		// Big teal glow: the game's own search glow frame (140x180, origin 52,52; frame 1 = teal).
		const double gs = n.w / 64.0 * 1.2;
		calls.Push(DrawSprite("spr_run_launcher_warlord_v2_search", 1, cx - (70 - 52) * gs, cy - (90 - 52) * gs, gs, gs, 0xFFFFFF, 0.95));
		// Bright gold ring (spr_search_border_round: 84x84, origin 20,20).
		const double rs = n.w * 1.9 / 84.0;
		calls.Push(DrawSprite("spr_search_border_round", 0, cx - (42 - 20) * rs, cy - (42 - 20) * rs, rs, rs, 0xFFFFFF, 1.0));
	}
	sj::Json c = Cmd("overlay");
	c.Add("owner", "NetherSearch");
	c.Add("event", "gml_Object_obj_ui_next_gen_Draw_64");
	c.Add("calls", std::move(calls));
	if (Request(c)) g_OverlayOn = true;
}

static void SettingChanged(const char* Event, const char* DataJson, void* User)
{
	try
	{
		sj::Json data = sj::Parse(DataJson ? DataJson : "");
		if (data.GetStr("mod") != MOD_NAME) return;
		const std::string key = data.GetStr("key");
		const bool val = data.GetBool("value", true);
		if (key == "remember") g_Remember = val;
		else if (key == "ring") { g_Ring = val; g_OverlaySig.clear(); }
		else if (key == "hotkey") g_Hotkey = val;
	}
	catch (...) {}
}

static void Register()
{
	AurieInterfaceBase* base = nullptr;
	if (!AurieSuccess(ObGetInterface(SLORMAPI_INTERFACE_NAME, base)) || !base)
	{
		static bool loggedFail = false;
		if (!loggedFail) { loggedFail = true; Log("SlormAPI interface not found yet"); }
		return;
	}
	g_Api = static_cast<SlormAPIInterface*>(base);

	sj::Json reg = Cmd("register_mod");
	reg.Add("name", MOD_NAME);
	reg.Add("file", "NetherSearch.dll");
	reg.Add("version", MOD_VERSION);
	reg.Add("author", MOD_AUTHOR);
	reg.Add("description", "Remembers the Netherworld search, highlights matching nodes, Ctrl+F opens the search bar");
	sj::Json needs = sj::Json::Object();
	needs.Add("SlormAPI", "2.0.0");
	reg.Add("requires", std::move(needs));
	reg.Add("game", "1.0.2c");
	Request(reg);

	sj::Json settings = sj::Json::Array();
	auto addBool = [&settings](const char* key, const char* label, const char* help, bool def)
	{
		sj::Json s = sj::Json::Object();
		s.Add("key", key); s.Add("label", label); s.Add("help", help); s.Add("type", "bool"); s.Add("default", def);
		settings.Push(std::move(s));
	};
	addBool("remember", "Remember the search text", "Restores the Netherworld search when the window is opened again", true);
	addBool("ring", "Bright marker on search matches", "Glow and ring on the map nodes that match the search", true);
	addBool("hotkey", "Ctrl+F opens the search", "Opens the search bar in the Expeditions window", true);
	sj::Json sc = Cmd("register_settings");
	sc.Add("mod", MOD_NAME);
	sc.Add("settings", std::move(settings));
	if (std::optional<sj::Json> vals = Request(sc))
	{
		g_Remember = vals->GetBool("remember", true);
		g_Ring = vals->GetBool("ring", true);
		g_Hotkey = vals->GetBool("hotkey", true);
	}

	sj::Json md = Cmd("mod_data");
	md.Add("mod", MOD_NAME);
	if (std::optional<sj::Json> data = Request(md))
		if (data->type == sj::Json::Obj) g_Saved = data->GetStr("search", "");

	g_Api->Subscribe("setting_changed", SettingChanged, nullptr);
	g_Registered = true;
	Log("registered; saved=%s", g_Saved.c_str());
}

static void SlowTick()
{
	if (!g_Registered) return;

	sj::Json cmds = sj::Json::Array();
	auto mk = [](const char* path, int depth)
	{
		sj::Json c = sj::Json::Object();
		c.Add("cmd", "get"); c.Add("path", path); c.Add("root", UI_OBJ); c.Add("depth", depth);
		return c;
	};
	cmds.Push(mk("menu_show", 0));
	cmds.Push(mk("search_bar_open", 0));
	cmds.Push(mk("search_bar_str", 0));
	cmds.Push(mk("search_bar_array", 1));
	cmds.Push(mk("mba", 2));
	sj::Json batch = Cmd("batch");
	batch.Add("cmds", std::move(cmds));
	std::optional<sj::Json> res = Request(batch);
	if (!res || res->type != sj::Json::Arr || res->a.size() < 5) return;

	auto resultAt = [&res](size_t i) -> const sj::Json*
	{
		const sj::Json& e = res->a[i];
		if (e.type != sj::Json::Obj) return nullptr;
		return e.Find("result");
	};

	const sj::Json* menuJ = resultAt(0);
	const std::string menu = (menuJ && menuJ->type == sj::Json::Str) ? menuJ->s : "";
	if (menu != MENU)
	{
		g_WasOpen = false;
		g_MenuLauncher = false;
		g_SearchOpen = false;
		if (g_OverlayOn || !g_OverlaySig.empty()) { ClearOverlay(); g_OverlaySig.clear(); }
		return;
	}
	g_MenuLauncher = true;

	const sj::Json* openJ = resultAt(1);
	bool open = openJ && openJ->type == sj::Json::Bool && openJ->b;
	const sj::Json* strJ = resultAt(2);
	std::string str = (strJ && strJ->type == sj::Json::Str) ? strJ->s : "";

	if (!g_WasOpen)
	{
		g_WasOpen = true;
		if (g_Remember && !g_Saved.empty() && !open)
		{
			Restore(g_Saved);
			open = true;
			str = g_Saved;
		}
	}
	g_SearchOpen = open;

	if (g_Remember && open && !g_Restoring && str != g_Saved)
	{
		g_Saved = str;
		StoreSaved();
	}

	// ---- markers on the matching nodes ----
	if (!g_Ring)
	{
		if (g_OverlayOn || !g_OverlaySig.empty()) { ClearOverlay(); g_OverlaySig.clear(); }
		return;
	}

	std::vector<Node> nodes;
	const sj::Json* arrJ = resultAt(3);
	const sj::Json* mbaJ = resultAt(4);
	if (!str.empty() && arrJ && arrJ->type == sj::Json::Arr && mbaJ && mbaJ->type == sj::Json::Arr)
	{
		std::vector<int> matched;
		for (size_t i = 0; i < arrJ->a.size(); ++i)
			if (arrJ->a[i].type == sj::Json::Bool && arrJ->a[i].b) matched.push_back(static_cast<int>(i));
		if (!matched.empty())
		{
			for (const sj::Json& e : mbaJ->a)
			{
				if (e.type != sj::Json::Arr || e.a.size() < 9) continue;
				if (e.a[0].type != sj::Json::Str || e.a[0].s != "Warlords") continue;
				if (e.a[8].type != sj::Json::Num) continue;
				const int idx = static_cast<int>(e.a[8].n + 0.5);
				if (std::find(matched.begin(), matched.end(), idx) == matched.end()) continue;
				if (e.a[2].type != sj::Json::Num || e.a[3].type != sj::Json::Num || e.a[4].type != sj::Json::Num || e.a[5].type != sj::Json::Num) continue;
				nodes.push_back(Node{ e.a[2].n, e.a[3].n, e.a[4].n, e.a[5].n, idx });
			}
		}
	}

	std::string sig = str + "|";
	for (const Node& n : nodes)
	{
		char buf[128];
		snprintf(buf, sizeof(buf), "%.1f,%.1f,%.1f,%.1f;", n.x, n.y, n.w, n.h);
		sig += buf;
	}
	if (sig != g_OverlaySig)
	{
		g_OverlaySig = sig;
		if (nodes.empty()) ClearOverlay();
		else SendOverlay(nodes);
	}
}

static void KeyTick()
{
	if (!g_Registered || !g_Hotkey || !g_MenuLauncher) return;
	sj::Json cmds = sj::Json::Array();
	auto mkCall = [](const char* fn, int arg)
	{
		sj::Json c = sj::Json::Object();
		c.Add("cmd", "call"); c.Add("fn", fn);
		sj::Json args = sj::Json::Array(); args.Push(arg);
		c.Add("args", std::move(args));
		return c;
	};
	cmds.Push(mkCall("keyboard_check", 17));
	cmds.Push(mkCall("keyboard_check_pressed", 70));
	sj::Json batch = Cmd("batch");
	batch.Add("cmds", std::move(cmds));
	std::optional<sj::Json> r = Request(batch);
	if (!r || r->type != sj::Json::Arr || r->a.size() < 2) return;
	const sj::Json* ctrl = r->a[0].Find("result");
	const sj::Json* fkey = r->a[1].Find("result");
	auto truthy = [](const sj::Json* j) { return j && ((j->type == sj::Json::Bool && j->b) || (j->type == sj::Json::Num && j->n != 0)); };
	if (!truthy(ctrl) || !truthy(fkey)) return;
	if (!g_SearchOpen)
	{
		if (g_Remember && !g_Saved.empty()) Restore(g_Saved);
		else CallScript("scr_menu_search_open");
		g_SearchOpen = true;
		Log("Ctrl+F: search opened");
	}
	else
	{
		// Already open: focus it and put the caret at the end, so typing appends a second word.
		SetVar("search_bar_active", true);
		const sj::Json cur = GetVar("search_bar_str");
		if (cur.type == sj::Json::Str)
			SetVar("search_bar_edit", TextLength(cur.s));
	}
}

static void Tick()
{
	const ULONGLONG now = GetTickCount64();
	if (now >= g_NextSlow)
	{
		g_NextSlow = now + 80;
		SlowTick();
	}
	KeyTick();
}

// Runs for every GameMaker code event (once per frame for the UI object's Step), on the game thread.
//
// NOTE: Event.Call() / Event.CalledOriginal() / Event.Result() are intentionally NOT used: FunctionWrapper holds an
// MSVC std::function, whose layout is not compatible with the MinGW (libstdc++) build of this DLL. YYToolkit's
// HkExecuteIt itself runs the original event when no callback called it (Hooks.cpp), so the game works normally.
// The wrapper's first member is the packed tuple (self, other, code, args, flags) of plain pointers.
static void CodeCallback(FWCodeEvent& Event)
{
	static CCode* stepCode = nullptr;
	void** raw = reinterpret_cast<void**>(&Event);
	CCode* code = reinterpret_cast<CCode*>(raw[2]);
	if (!code) return;
	if (code != stepCode)
	{
		if (stepCode) return;
		const char* name = code->m_Name;
		if (!name || strcmp(name, "gml_Object_obj_ui_next_gen_Step_0") != 0) return;
		stepCode = code;
		Log("hooked UI Step event");
	}
	if (!g_Registered)
	{
		Register();
		if (!g_Registered) return;
	}
	Tick();
}

EXPORTED AurieStatus ModuleInitialize(IN AurieModule* Module, IN const fs::path& ModulePath)
{
	g_Yytk = YYTK::GetInterface();
	if (!g_Yytk) return AURIE_MODULE_DEPENDENCY_NOT_RESOLVED;
	AurieStatus status = g_Yytk->CreateCallback(Module, EVENT_OBJECT_CALL, reinterpret_cast<PVOID>(CodeCallback), 0);
	if (!AurieSuccess(status))
	{
		DbgPrintEx(LOG_SEVERITY_ERROR, "[NetherSearch] callback failed: %s", AurieStatusToString(status));
		return status;
	}
	Log("v%s loaded", MOD_VERSION);
	return AURIE_SUCCESS;
}

EXPORTED AurieStatus ModuleUnload(IN AurieModule* Module, IN const fs::path& ModulePath)
{
	if (g_Yytk) g_Yytk->RemoveCallback(Module, reinterpret_cast<PVOID>(CodeCallback));
	if (g_OverlayOn && g_Api) ClearOverlay();
	return AURIE_SUCCESS;
}
