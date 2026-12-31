#pragma once
#include "macro.h"
#include "ui.h"

struct SIZEF { float cx; float cy; };
struct RECTF { float left; float top; float right; float bottom; };

enum class InterpreterResult
{
	r_exit,
	r_continue,
	r_break,
	r_top
};
enum class QiEvent
{
	wid_close = QEvent::User + 1,
	main_show,
	main_hide,
	main_fucus_change,
	rec_start,
	rec_stop,
	rec_close,
	mac_edit_enter,
	mac_edit_exit,
	mac_edit_exit_d,
	mac_load,
	edt_debug_pause,
	var_reload,
	key_reset,
	lang_notify,
	lang_reload
};

template<class T>
class AutoUnique : public std::unique_ptr<T>
{
	using base = std::unique_ptr<T>;
public:
	AutoUnique() : base(std::make_unique<T>()) {}
	AutoUnique(const base& u) : base(std::make_unique<T>(*u)) {}
	AutoUnique(const AutoUnique& u) : base(std::make_unique<T>(*u)) {}
	AutoUnique(base&& u) : base(std::move(u)) {}
	AutoUnique(AutoUnique&& u) : base(std::move(u)) {}
	AutoUnique& operator=(const base& u) { base::operator=(std::make_unique<T>(*u)); }
	AutoUnique& operator=(const AutoUnique& u) { base::operator=(std::make_unique<T>(*u)); }
	AutoUnique& operator=(base&& u) { base::operator=(std::move(u)); }
	AutoUnique& operator=(AutoUnique&& u) { base::operator=(std::move(u)); }
};

struct Clicker
{
	enum Mode { press, toggle, bind, replace };
	bool state = false;
	short key1 = VK_LBUTTON;
	short key2 = VK_LBUTTON;
	int interval = 100;
	int count = 0;
	int mode = press;
	QiClickerThread thread;
};
using Clickers = QiVector<Clicker>;

struct MsgViewInfo
{
	enum
	{
		_msg,
		_war,
		_err
	};
	size_t level = _msg;
	time_t time = ::time(nullptr);
	QString text;
	QString macro;
};
using MsgViewInfos = QiVector<MsgViewInfo>;
class MsgViewEvent : public QEvent
{
	const MsgViewInfo _info;
public:
	enum Type
	{
		setText = QEvent::User + 1,
		newLine,
		clear,
		show,
		hide
	};
	MsgViewEvent(int type) : QEvent(static_cast<QEvent::Type>(type)) {}
	MsgViewEvent(int type, const MsgViewInfo& info) : QEvent(static_cast<QEvent::Type>(type)), _info(info) {}
	MsgViewInfo info() const { return _info; }
};

struct FuncData
{
	struct QuickClick
	{
		bool state = false;
		int mode = 0;
		int key = VK_LBUTTON;
		int delay = 200;
		QiQuickClickThread thread;
	} quickClick;
	struct ShowClock
	{
		bool state = false;
		int key = VK_MENU;
	} showClock;
	struct WndActive
	{
		bool state = false;
		WndInfo wndInfo;
		QiWindowBindThread thread;
	} wndActive;
};
struct ClickData
{
	Clickers clickers;
};
struct SettingsData
{
	enum AutoEnableMode
	{
		AE_disable = 0,
		AE_lostFocus = 1,
		AE_windowHidden = 2
	};

	QString lang;
	QString ocr_current;
	int ocr_thread = 0;
	int save_type = Macro::StorageType::JSON;
	int theme = 0;
	int autoEnableMode = AE_lostFocus;
	short key1 = VK_F8;
	short key2 = 0;
	short recKey = VK_F8;
#ifdef Q_DRIVER
	bool driver = false;
#endif
	bool recTrack = true;
	bool showTips = false;
	bool audFx = false;
	bool minMode = false;
	bool pad = false;
	bool allScreen = false;
	bool forceBreak = false;
	// eidt
	bool tabLock = false;
	bool tabHideTip = false;
	bool markPoint = false;
	QSize editSize;
	QSize mainSize;
};
struct GroupData
{
	std::map<QString, bool> fold;
	QiVector<QString> sort;
};
struct Widget
{
	bool dialogActive = false; // pop settings
	bool mainActive = false;
	bool helpActive = false;
	bool onload = false; // prevent status toggle if macros is not loaded
	QWidget* main = nullptr;
	QWidget* macro = nullptr;
	QWidget* trigger = nullptr;
	QWidget* func = nullptr;
	QWidget* click = nullptr;
	QWidget* settings = nullptr;
	QWidget* about = nullptr;
	QWidget* record = nullptr;
	QWidget* edit = nullptr;
	QWidget* help = nullptr;
	QWidget* varView = nullptr;
	QWidget* msgView = nullptr;
	AutoUnique<Macro> editMacro; // used by EditUi

	// prevent status toggle
	bool active() const
	{
		return mainActive || dialogActive || helpActive;
	}
	void show() const
	{
		if (main) QApplication::postEvent(main, new QEvent(static_cast<QEvent::Type>(QiEvent::main_show)));
	}
	void hide() const
	{
		if (main) QApplication::postEvent(main, new QEvent(static_cast<QEvent::Type>(QiEvent::main_hide)));
	}
	void fucusChange() const
	{
		if (main) QApplication::postEvent(main, new QEvent(static_cast<QEvent::Type>(QiEvent::main_fucus_change)));
	}
	void recordStart() const
	{
		if (record) QApplication::postEvent(record, new QEvent(static_cast<QEvent::Type>(QiEvent::rec_start)));
	}
	void recordStop() const
	{
		if (record) QApplication::postEvent(record, new QEvent(static_cast<QEvent::Type>(QiEvent::rec_stop)));
	}
	void recordClose() const
	{
		if (record) QApplication::postEvent(record, new QEvent(static_cast<QEvent::Type>(QiEvent::rec_close)));
	}
	void macroLoad() const
	{
		if (macro) QApplication::postEvent(macro, new QEvent(static_cast<QEvent::Type>(QiEvent::mac_load)));
	}
	void macroEdit() const
	{
		if (macro) QApplication::postEvent(macro, new QEvent(static_cast<QEvent::Type>(QiEvent::mac_edit_enter)));
	}
	void macroEdited(bool save = true) const
	{
		if (macro) QApplication::postEvent(macro, new QEvent(static_cast<QEvent::Type>((save ? QiEvent::mac_edit_exit : QiEvent::mac_edit_exit_d))));
	}
	void editClose() const
	{
		if (edit) QApplication::postEvent(edit, new QEvent(static_cast<QEvent::Type>(QiEvent::wid_close)));
	}
	void editDebugPause() const
	{
		if (edit) QApplication::postEvent(edit, new QEvent(static_cast<QEvent::Type>(QiEvent::edt_debug_pause)));
	}
	void varViewReload() const
	{
		if (varView && !varView->isHidden()) QApplication::postEvent(varView, new QEvent(static_cast<QEvent::Type>(QiEvent::var_reload)));
	}
	void msgViewSet(const QString& text) const
	{
		if (msgView)
		{
			MsgViewInfo info;
			info.text = text;
			QApplication::postEvent(msgView, new MsgViewEvent(MsgViewEvent::Type::setText, info));
		}
	}
	void msgViewAdd(const MsgViewInfo& info) const
	{
		if (msgView) QApplication::postEvent(msgView, new MsgViewEvent(MsgViewEvent::Type::newLine, info));
	}
	void msgViewClear() const
	{
		if (msgView) QApplication::postEvent(msgView, new MsgViewEvent(MsgViewEvent::Type::clear));
	}
	void msgViewShow() const
	{
		if (msgView) QApplication::postEvent(msgView, new MsgViewEvent(MsgViewEvent::Type::show));
	}
	void msgViewHide() const
	{
		if (msgView) QApplication::postEvent(msgView, new MsgViewEvent(MsgViewEvent::Type::hide));
	}
	void keyEditReload() const
	{
		if (macro) QApplication::postEvent(macro, new QEvent(static_cast<QEvent::Type>(QiEvent::key_reset)));
		if (trigger) QApplication::postEvent(trigger, new QEvent(static_cast<QEvent::Type>(QiEvent::key_reset)));
		if (func) QApplication::postEvent(func, new QEvent(static_cast<QEvent::Type>(QiEvent::key_reset)));
		if (settings) QApplication::postEvent(settings, new QEvent(static_cast<QEvent::Type>(QiEvent::key_reset)));
	}
	void langNotify() const
	{
		if (main) QApplication::postEvent(main, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_notify)));
	}
	void langReload() const
	{
		if (main) QApplication::postEvent(main, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (macro) QApplication::postEvent(macro, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (trigger) QApplication::postEvent(trigger, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (func) QApplication::postEvent(func, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (click) QApplication::postEvent(click, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (settings) QApplication::postEvent(settings, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (about) QApplication::postEvent(about, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (help) QApplication::postEvent(help, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (varView) QApplication::postEvent(varView, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
		if (msgView) QApplication::postEvent(msgView, new QEvent(static_cast<QEvent::Type>(QiEvent::lang_reload)));
	}
};

class KeyState : protected Qi::KeyMap
{
	using base = Qi::KeyMap;
	std::mutex m;
public:
	KeyState() { base::fill(false); };
	KeyState(const KeyState&) { base::fill(false); };
	KeyState(KeyState&) { base::fill(false); };
	KeyState& operator=(const KeyState&) { fill(false); };
	KeyState& operator=(KeyState&) { fill(false); };
	void set(size_t key, bool state) { m.lock(); base::operator[](key) = state; m.unlock(); }
	bool get(size_t key) { m.lock(); bool state = base::operator[](key); m.unlock(); return state; }
	bool operator[](size_t key) { m.lock(); bool state = base::operator[](key); m.unlock(); return state; }
	void fill(bool state) { m.lock(); base::fill(state); m.unlock(); };
	void clear() { fill(false); };
};

namespace Qi
{
	inline QString title;
	inline QString about;
	inline size_t ocr_ver = 0;
	inline QiOcrModule ocr;
#ifdef Q_DRIVER
	inline QiDriverModule driver;
#endif
	// style
	inline QApplication* application = nullptr;
	inline QiUi::QuickInputUi ui;
	// state
	inline std::atomic_bool state = false; // state toggle flag
	// record
	inline std::atomic_bool recordState = false;
	inline std::atomic_bool recording = false;
	inline clock_t recordClock = 0;
	inline HWND recordWindow = 0;
	// macro
	inline Actions record;
	inline Actions clipboard;
	inline MacroGroups macroGroups;
	inline MacroPointers macroActive;
	// data
	inline FuncData fun;
	inline ClickData click;
	inline SettingsData set;
	inline GroupData group;
	inline Widget widget;
	inline QPopText* popText = nullptr;
	inline QWindowSelector* windowSelector = nullptr;
	// input
	inline KeyMap keyState; // use for trigger, single threaded
	inline KeyMap keyReplace; // use for replace clicker, single threaded
	inline KeyState keyBlock;
	inline std::atomic_int curBlock = 0;
#ifdef Q_KEYEDIT_PAD_ENABLED
	inline XBoxPad xboxpad;
#endif
	// other
	inline QiControlThread control_thread;
	inline QiDisplayUpdateThread display_update;
	inline RECT primaryScreen = {};
	inline RECT virtualScreen = {};

	QJsonObject toJson();
	void fromJson(const QJsonObject& json);
}