#pragma once
#include "inc_external.h"
#include <src/tools/tools.h>
// custom widget
#include <QFrameless.h>
#include <QKeyEdit.h>
#include <QPopText.h>
#include <QWindowSelector.h>
#include <QColorSelector.h>
#include <QPointSelector.h>
#include <QRectSelector.h>
#include <QDistanceSelector.h>
#include <QPointView.h>
#include <QRectView.h>
#include <QTextDialog.h>
#include <QCodeDialog.h>

// resource
#include <res/QuickInput.h>

// modules
#include <src/ocr/QiOcrInterface.h>
#ifdef Q_DRIVER
#include <src/driver/QiDriver.h>
#endif

#include "ui.h"
#include "lang.h"

struct DataRole
{
	enum
	{
		id = Qt::UserRole,
		type,
		group,
		macro,
		lang
	};
};
struct Prop
{
	static constexpr const char* style_group = "group";
	static constexpr const char* lang_save = "lang";
};

// quickinput
namespace Qi
{
	constexpr int key_info = 214;
#ifdef Q_KEYEDIT_PAD_ENABLED
	constexpr int key_size = XBoxPad::end;
#else
	constexpr int key_size = 255;
#endif
	constexpr int ocr_thread_max = 8;

	using KeyMap = std::array<bool, Qi::key_size>;

	inline std::atomic_bool run = false; // is macro runable
	inline std::atomic_int debug = 0;
	inline const QString dir = QDir::fromNativeSeparators(QString::fromStdWString(Path::RemoveFile(Process::exePath())));
	inline const QString folder = dir.mid(dir.lastIndexOf('/') + 1);
	inline const QString macroDir = dir + "/macro/";
	inline const QString macroType = ".json";
	inline const QString macroQimType = ".qim";
	inline const QString emacroType = ".emacro";
	inline const QString ocrDir = dir + "/OCR/";
	inline const QString ocrDll = dir + "/OCR/qiocr.dll";
	inline const std::wstring ocrDet = L"ppdet.onnx";
	inline const std::wstring ocrRec = L"ppocr.onnx";
	inline const std::wstring ocrKeys = L"ppocr.keys";
	inline const QString langType = ".qit";
	inline const QString langDir = dir + "/lang/";
	inline const QString savedVarFile = "QuickInput.var";
	inline const QString configFile = "QuickInput.json";
	inline QString version;
	inline HICON ico = LoadIconW(GetModuleHandleW(nullptr), L"ICOAPP");
	void init();
	[[noreturn]] void exit(int code = 0);
}

#define CheckKeyToClose \
if ((e->type() == QEvent::KeyPress) || (e->type() == QEvent::KeyRelease))\
{\
QKeyEvent* keyEvent = (QKeyEvent*)e;\
if ((keyEvent->key() == Qt::Key_Escape) || (keyEvent->key() == Qt::Key_Return) || keyEvent->key() == Qt::Key_Enter || (keyEvent->key() == Qt::Key_Space)) return true;\
}
#define DisableKeyToClose \
bool event(QEvent* e)\
{\
	if ((e->type() == QEvent::KeyPress) || (e->type() == QEvent::KeyRelease))\
	{\
		QKeyEvent* keyEvent = (QKeyEvent*)e;\
		if ((keyEvent->key() == Qt::Key_Escape) || (keyEvent->key() == Qt::Key_Return) || keyEvent->key() == Qt::Key_Enter || (keyEvent->key() == Qt::Key_Space)) return true;\
	}\
	return QDialogFrameless::event(e);\
}