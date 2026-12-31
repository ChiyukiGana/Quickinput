#include "inc_header.h"

struct QiMacroWorker : QiWorkerWithArgs<bool, Macro*, std::condition_variable&>
{
	bool running = true;
	Macro* macro = nullptr;
	using QiWorkerWithArgs::QiWorkerWithArgs;
	bool invalid()
	{
		return !Qi::run || m_stop || (macro->timer && !QiTime::in(macro->timerStart, macro->timerEnd));
	}
	void run(bool isRunning, Macro* macro, std::condition_variable& ready) override
	{
		QiInterpreter interpreter(*macro, isRunning, *this);
		this->running = isRunning;
		this->macro = macro;
		ready.notify_all();

		macro->script_interpreter.clearLocals();
		macro->script_interpreter.setWorker(this);
		macro->script_interpreter.setForceStop(macro->forceStop);
		macro->script_interpreter.setValue(QiScriptInterpreter::var_macro_name, macro->name.toStdString());
		Qi::widget.varViewReload();

		srand(clock());
		try {
			if (isRunning)
			{
				if (Qi::run)
				{
					bool timerOnce = false;
					do
					{
						if (macro->timer)
						{
							Qi::popText->Popup(lang_trans("宏") + "：" + macro->name + QString(timerOnce ? lang_trans("已超时结束，等待下一次运行") : lang_trans("等待运行")));
							while (Qi::run && !m_stop && (macro->timer && !(QiTime::in(macro->timerStart, macro->timerEnd)))) Sleep(1);
						}

						// init script
						macro->script_interpreter.interpretAll(macro->script.toStdString());
						Qi::widget.varViewReload();

						Qi::curBlock += macro->curBlock;
						// entry actions
						interpreter.setActions(macro->acEnt);
						if (interpreter.ActionInterpreter(macro->acEnt) != InterpreterResult::r_exit)
						{
							interpreter.setActions(macro->acRun);
							if (macro->count && macro->mode != Macro::sw)
							{
								for (size_t i = 0; i < macro->count && !invalid(); i++) if (interpreter.ActionInterpreter(macro->acRun) != InterpreterResult::r_continue) break;
							}
							else if (!macro->count || macro->mode == Macro::sw)
							{
								while (!invalid()) if (interpreter.ActionInterpreter(macro->acRun) != InterpreterResult::r_continue) break;
							}
						}
						Qi::curBlock -= macro->curBlock;

						// end actions
						if (Qi::run) macro->thread.end_start(macro);

						timerOnce = true;
					} while (Qi::run && !m_stop && macro->timer);
				}
				else if (Qi::debug)
				{
					Qi::curBlock += macro->curBlock;
					macro->script_interpreter.interpretAll(macro->script.toStdString());
					Qi::widget.varViewReload();
					interpreter.setActions(Qi::debug == 1 ? macro->acRun : macro->acEnt);
					interpreter.ActionInterpreter(Qi::debug == 1 ? macro->acRun : macro->acEnt);
					Qi::curBlock -= macro->curBlock;
				}
			}
			else
			{
				Qi::curBlock += macro->curBlock;
				if (Qi::run || Qi::debug)
				{
					interpreter.setActions(macro->acEnd);
					interpreter.ActionInterpreter(macro->acEnd);
				}
				Qi::curBlock -= macro->curBlock;
			}
		}
		catch (const ScriptException& e) { QiTr::UnBlock(); e.show(lang_trans("初始化脚本").toStdString()); }

		macro->script_interpreter.clearProperty();
		macro->script_interpreter.setWorker(nullptr);
	}
};
void QiMacroThread::start(Macro* macro, bool running)
{
	if (macro->wndState)
	{
		macro->wndInput.wnd = macro->wndInfo.wnd;
		macro->wndInput.child = macro->wndInfo.child;
		if (!macro->wndInput.active())
		{
			macro->wndInfo.update_fromName();
			macro->wndInput.wnd = macro->wndInfo.wnd;
			if (!macro->wndInput.wnd) macro->wndInput.wnd = (macro->wndInfo = QiFn::WindowSelector()).wnd;
			if (!macro->wndInput.wnd)
			{
				Qi::popText->Popup(lang_trans("窗口失效"));
				return;
			}
		}
	}
	std::mutex mutex;
	std::condition_variable cv;
	std::unique_lock lock(mutex);
	QiThreadManager::start<QiMacroWorker>(static_cast<bool>(running), reinterpret_cast<Macro*>(macro), reinterpret_cast<std::condition_variable&>(cv));
	cv.wait(lock);
}
void QiMacroThread::run_start(Macro* macro)
{
	start(macro, true);
}
void QiMacroThread::end_start(Macro* macro)
{
	if (macro->acEnd.not_empty()) start(macro, false);
	else stop();
}
bool QiMacroThread::run_active()
{
	lock();
	const QiWorker* worker = worker_last();
	bool active = worker && !worker->m_stop && reinterpret_cast<const QiMacroWorker*>(worker)->running;
	unlock();
	return active;
}
bool QiMacroThread::end_active()
{
	lock();
	const QiWorker* worker = worker_last();
	bool active = worker && !worker->m_stop && !reinterpret_cast<const QiMacroWorker*>(worker)->running;
	unlock();
	return active;
}


struct QiQuickClickWorker : QiWorker
{
	void run() override
	{
		srand(clock());
		int dmax = 0, dmin = 0, umax = 0, umin = 0;
		if (Qi::fun.quickClick.delay > 200) dmax = 70, dmin = 30, umax = umin = Qi::fun.quickClick.delay - 200;
		else if (Qi::fun.quickClick.delay > 1) dmax = umax = (Qi::fun.quickClick.delay >> 1) + (Qi::fun.quickClick.delay >> 2), dmin = umin = (Qi::fun.quickClick.delay >> 1) - (Qi::fun.quickClick.delay >> 2);
		else if (Qi::fun.quickClick.delay == 1) dmax = umax = 1, dmin = umin = 0;
		while (Qi::run && !m_stop)
		{
			Input::State(Qi::fun.quickClick.key, true, Qi::key_info);
			sleep(Rand(dmax, dmin));
			Input::State(Qi::fun.quickClick.key, false, Qi::key_info);
			sleep(Rand(umax, umin));
		}
	}
};
void QiQuickClickThread::start()
{
	QiThreadManager::start<QiQuickClickWorker>();
}

struct QiClickerWorker : QiWorkerWithArgs<Clicker*>
{
	using QiWorkerWithArgs::QiWorkerWithArgs;
	bool isInvalid()
	{
		return !Qi::run || m_stop;
	}
	void sleep(double ms)
	{
		if (ms <= 0.0) return;
		AccurateSleep(ms, [this] { return !isInvalid(); });
	}
	void run(Clicker* clicker) override
	{
		srand(clock());
		int dmax = 0, dmin = 0, umax = 0, umin = 0;
		if (clicker->interval > 200) dmax = 70, dmin = 30, umax = umin = clicker->interval - 200;
		else if (clicker->interval > 1) dmax = umax = (clicker->interval >> 1) + (clicker->interval >> 2), dmin = umin = (clicker->interval >> 1) - (clicker->interval >> 2);
		else if (clicker->interval == 1) dmax = umax = 1, dmin = umin = 0;
		if (clicker->mode == Clicker::Mode::toggle || clicker->count < 1)
		{
			while (Qi::run && !m_stop)
			{
				Input::State(clicker->key2, true, Qi::key_info);
				sleep(Rand(dmax, dmin));
				Input::State(clicker->key2, false, Qi::key_info);
				sleep(Rand(umax, umin));
			}
		}
		else
		{
			for (int i = 0; i < clicker->count && Qi::run && !m_stop; i++)
			{
				Input::State(clicker->key2, true, Qi::key_info);
				sleep(Rand(dmax, dmin));
				Input::State(clicker->key2, false, Qi::key_info);
				sleep(Rand(umax, umin));
			}
		}
	}
};
void QiClickerThread::start(Clicker* self)
{
	QiThreadManager::start<QiClickerWorker>(reinterpret_cast<Clicker*>(self));
}

struct QiWindowBindWorker : QiWorker
{
	void run() override
	{
		WndMatch wm;
		while (Qi::state)
		{
			wm.update();
			bool match = wm.match(Qi::fun.wndActive.wndInfo.name, Qi::fun.wndActive.wndInfo.clas, Qi::fun.wndActive.wndInfo.proc);

			if (!Qi::run && match)
			{
				Qi::run = true;
				if (Qi::set.showTips) QiFn::WindowPop(Qi::fun.wndActive.wndInfo.name, true);
				if (Qi::set.audFx) QiFn::SoundPlay(Qi::ui.pop.we.s, false);
			}
			else if (Qi::run && !match)
			{
				Qi::run = false;
				if (Qi::set.showTips) QiFn::WindowPop(Qi::fun.wndActive.wndInfo.name, false);
				if (Qi::set.audFx) QiFn::SoundPlay(Qi::ui.pop.wd.s, false);
			}
			Sleep(128);
		}
	}
};
void QiWindowBindThread::start()
{
	QiThreadManager::start<QiWindowBindWorker>();
}


struct QiScriptTestWorker : QiWorkerWithArgs<const std::string&, std::condition_variable&>
{
	using QiWorkerWithArgs::QiWorkerWithArgs;
	void run(const std::string& code, std::condition_variable& cv) override
	{
		std::string c = code;
		cv.notify_all();
		try { AutoUnique<QiScriptInterpreter> inter; inter->setWorker(this); inter->interpretAll(c); }
		catch (const ScriptException& e) { e.show(e); }
	}
};
void QiScriptTestThread::start(const std::string& code)
{
	std::mutex mutex;
	std::condition_variable cv;
	std::unique_lock lock(mutex);
	QiThreadManager::start<QiScriptTestWorker>(code, reinterpret_cast<std::condition_variable&>(cv));
	cv.wait(lock);
}


struct QiControlWorker : QiWorker
{
	void run() override
	{
		while (true)
		{
			if (Qi::set.forceBreak)
			{
				if (Qi::set.recKey && Input::isPress(Qi::set.recKey))
				{
					const std::chrono::system_clock::time_point startTime = std::chrono::system_clock::now();
					while (Input::isPress(Qi::set.recKey))
					{
						const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - startTime);
						if (elapsed.count() >= 3000)
						{
							ExitProcess(0);
						}
						Sleep(100);
					}
				}
				if (Qi::set.key1 || Qi::set.key2)
				{
					if ((Qi::set.key1 ? Input::isPress(Qi::set.key1) : true) && (Qi::set.key2 ? Input::isPress(Qi::set.key2) : true))
					{
						const std::chrono::system_clock::time_point startTime = std::chrono::system_clock::now();
						while ((Qi::set.key1 ? Input::isPress(Qi::set.key1) : true) && (Qi::set.key2 ? Input::isPress(Qi::set.key2) : true))
						{
							const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - startTime);
							if (elapsed.count() >= 2000)
							{
								Qi::run = false;
								QiTr::QiHook(false);
								QiTr::QiState(false);
								break;
							}
							Sleep(100);
						}
						while ((Qi::set.key1 ? Input::isPress(Qi::set.key1) : true) && (Qi::set.key2 ? Input::isPress(Qi::set.key2) : true));
					}
				}
			}
			Sleep(100);
		}
	}
};
void QiControlThread::start()
{
	QiThreadManager::start<QiControlWorker>();
}


struct QiDisplayUpdateWorker : QiWorker
{
	static LRESULT _stdcall DisplayUpdateProcess(HWND w, UINT m, WPARAM wp, LPARAM lp)
	{
		if (m == WM_DISPLAYCHANGE)
		{
			auto size = System::physPrimaryScreenSize();
			Qi::primaryScreen = { 0, 0, size.cx - 1, size.cy - 1 };
			Qi::virtualScreen = System::virtualScreenRect();
		}
		return DefWindowProcW(w, m, wp, lp);
	}
	void run() override
	{
		Window::Register(L"QuickInputDisplayUpdateClass", DisplayUpdateProcess);
		HWND wnd = Window::Create(L"QuickInputDisplayUpdate", L"QuickInputDisplayUpdateClass", WS_OVERLAPPED, 0, 100, 100, 0, 0);
		MSG msg;
		while (GetMessageW(&msg, wnd, 0, 0)) DispatchMessageW(&msg);
	}
};
void QiDisplayUpdateThread::start()
{
	QiThreadManager::start<QiDisplayUpdateWorker>();
}