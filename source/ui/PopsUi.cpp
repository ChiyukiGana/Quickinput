#include "PopsUi.h"
PopsUi::PopsUi()
{
	ui.setupUi(this);
	Init();
	Event();
	StyleGroup();
	LoadLanguage();
}

void PopsUi::Init()
{
#define pop_trans(s, s_, t) if(s_ == t) s = lang_trans(t);
	pop_trans(Qi::ui.pop.qe.t, Qi::ui.pop.qe_.t, QiUi::Text::popOn_);
	pop_trans(Qi::ui.pop.qd.t, Qi::ui.pop.qd_.t, QiUi::Text::popOff_);
	pop_trans(Qi::ui.pop.we.t, Qi::ui.pop.we_.t, QiUi::Text::popWndOn_);
	pop_trans(Qi::ui.pop.wd.t, Qi::ui.pop.wd_.t, QiUi::Text::popWndOff_);
	pop_trans(Qi::ui.pop.qce.t, Qi::ui.pop.qce_.t, QiUi::Text::popClickOn_);
	pop_trans(Qi::ui.pop.qcd.t, Qi::ui.pop.qcd_.t, QiUi::Text::popClickOff_);
	pop_trans(Qi::ui.pop.swe.t, Qi::ui.pop.swe_.t, QiUi::Text::popSwOn_);
	pop_trans(Qi::ui.pop.swd.t, Qi::ui.pop.swd_.t, QiUi::Text::popSwOff_);
	pop_trans(Qi::ui.pop.dwe.t, Qi::ui.pop.dwe_.t, QiUi::Text::popDownOn_);
	pop_trans(Qi::ui.pop.dwd.t, Qi::ui.pop.dwd_.t, QiUi::Text::popDownOff_);
	pop_trans(Qi::ui.pop.upe.t, Qi::ui.pop.upe_.t, QiUi::Text::popUpOn_);
	pop_trans(Qi::ui.pop.upd.t, Qi::ui.pop.upd_.t, QiUi::Text::popUpOff_);

	bind_text_edit.append(ui.enable_edit);
	bind_text_edit.append(ui.disable_edit);
	bind_text_edit.append(ui.window_on_edit);
	bind_text_edit.append(ui.window_off_edit);
	bind_text_edit.append(ui.click_on_edit);
	bind_text_edit.append(ui.click_off_edit);
	bind_text_edit.append(ui.switch_on_edit);
	bind_text_edit.append(ui.switch_off_edit);
	bind_text_edit.append(ui.down_on_edit);
	bind_text_edit.append(ui.down_off_edit);
	bind_text_edit.append(ui.up_on_edit);
	bind_text_edit.append(ui.up_off_edit);

	bind_sound_edit.append(ui.enable_sound_edit);
	bind_sound_edit.append(ui.disable_sound_edit);
	bind_sound_edit.append(ui.window_on_sound_edit);
	bind_sound_edit.append(ui.window_off_sound_edit);
	bind_sound_edit.append(ui.click_on_sound_edit);
	bind_sound_edit.append(ui.click_off_sound_edit);
	bind_sound_edit.append(ui.switch_on_sound_edit);
	bind_sound_edit.append(ui.switch_off_sound_edit);
	bind_sound_edit.append(ui.down_on_sound_edit);
	bind_sound_edit.append(ui.down_off_sound_edit);
	bind_sound_edit.append(ui.up_on_sound_edit);
	bind_sound_edit.append(ui.up_off_sound_edit);

	for (auto& i : bind_text_edit) {
		i->setAttribute(Qt::WA_Hover, true);
		i->installEventFilter(this);
	}
	bind_text_edit.resize(0);

	for (auto& i : bind_sound_edit) {
		i->setAttribute(Qt::WA_Hover, true);
		i->installEventFilter(this);
		i->setDialog(lang_trans("选择音频"), lang_trans("音频文件") + "(*.mp3 *.wav)", "C:/Windows/Media");
		i->setFiles(Qi::ui.sounds);
	}
	bind_sound_edit.resize(0);

	ui.disply_x_slider->setAttribute(Qt::WA_Hover, true);
	ui.disply_y_slider->setAttribute(Qt::WA_Hover, true);
	ui.disply_size_slider->setAttribute(Qt::WA_Hover, true);
	ui.disply_time_slider->setAttribute(Qt::WA_Hover, true);

	ui.disply_x_slider->installEventFilter(this);
	ui.disply_y_slider->installEventFilter(this);
	ui.disply_size_slider->installEventFilter(this);
	ui.disply_time_slider->installEventFilter(this);

	Update();
}
void PopsUi::Event()
{
	connect(ui.title_close_button, &QPushButton::clicked, this, &This::close);
	// text line edit
	connect(ui.enable_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qe.t = Qi::ui.pop.qe_.t = text; });
	connect(ui.disable_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qd.t = Qi::ui.pop.qd_.t = text; });
	connect(ui.window_on_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.we.t = Qi::ui.pop.we_.t = text; });
	connect(ui.window_off_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.wd.t = Qi::ui.pop.wd_.t = text; });
	connect(ui.click_on_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qce.t = Qi::ui.pop.qce_.t = text; });
	connect(ui.click_off_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qcd.t = Qi::ui.pop.qcd_.t = text; });
	connect(ui.switch_on_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.swe.t = Qi::ui.pop.swe_.t = text; });
	connect(ui.switch_off_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.swd.t = Qi::ui.pop.swd_.t = text; });
	connect(ui.down_on_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.dwe.t = Qi::ui.pop.dwe_.t = text; });
	connect(ui.down_off_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.dwd.t = Qi::ui.pop.dwd_.t = text; });
	connect(ui.up_on_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.upe.t = Qi::ui.pop.upe_.t = text; });
	connect(ui.up_off_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.upd.t = Qi::ui.pop.upd_.t = text; });

	// sound line edit
	connect(ui.enable_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qe.s = Qi::ui.pop.qe_.s = text; });
	connect(ui.disable_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qd.s = Qi::ui.pop.qd_.s = text; });
	connect(ui.window_on_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.we.s = Qi::ui.pop.we_.s = text; });
	connect(ui.window_off_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.wd.s = Qi::ui.pop.wd_.s = text; });
	connect(ui.click_on_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qce.s = Qi::ui.pop.qce_.s = text; });
	connect(ui.click_off_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.qcd.s = Qi::ui.pop.qcd_.s = text; });
	connect(ui.switch_on_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.swe.s = Qi::ui.pop.swe_.s = text; });
	connect(ui.switch_off_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.swd.s = Qi::ui.pop.swd_.s = text; });
	connect(ui.down_on_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.dwe.s = Qi::ui.pop.dwe_.s = text; });
	connect(ui.down_off_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.dwd.s = Qi::ui.pop.dwd_.s = text; });
	connect(ui.up_on_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.upe.s = Qi::ui.pop.upe_.s = text; });
	connect(ui.up_off_sound_edit, &QLineEdit::textEdited, this, [](const QString& text) { Qi::ui.pop.upd.s = Qi::ui.pop.upd_.s = text; });

	// button
	connect(ui.enable_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.qe); Qi::ui.pop.qe_.c = Qi::ui.pop.qe.c; Update(); }); 
	connect(ui.disable_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.qd); Qi::ui.pop.qe_.c = Qi::ui.pop.qd.c; Update(); });
	connect(ui.window_on_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.we); Qi::ui.pop.we_.c = Qi::ui.pop.we.c; Update(); });
	connect(ui.window_off_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.wd); Qi::ui.pop.we_.c = Qi::ui.pop.wd.c; Update(); });
	connect(ui.click_on_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.qce); Qi::ui.pop.qce_.c = Qi::ui.pop.qce.c; Update(); });
	connect(ui.click_off_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.qcd); Qi::ui.pop.qce_.c = Qi::ui.pop.qcd.c; Update(); });
	connect(ui.switch_on_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.swe); Qi::ui.pop.swe_.c = Qi::ui.pop.swe.c; Update(); });
	connect(ui.switch_off_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.swd); Qi::ui.pop.swe_.c = Qi::ui.pop.swd.c; Update(); });
	connect(ui.down_on_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.dwe); Qi::ui.pop.dwe_.c = Qi::ui.pop.dwe.c; Update(); });
	connect(ui.down_off_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.dwd); Qi::ui.pop.dwe_.c = Qi::ui.pop.dwd.c; Update(); });
	connect(ui.up_on_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.upe); Qi::ui.pop.upe_.c = Qi::ui.pop.upe.c; Update(); });
	connect(ui.up_off_button, &QPushButton::clicked, this, [this](bool) { SelectColor(Qi::ui.pop.upd); Qi::ui.pop.upe_.c = Qi::ui.pop.upd.c; Update(); });
	// slider
	connect(ui.disply_x_slider, &QSlider::valueChanged, this, [this](int value) { Qi::ui.pop.x = value; Qi::popText->setPosition(Qi::ui.pop.x, Qi::ui.pop.y); Qi::popText->Show("提示框位置"); });
	connect(ui.disply_y_slider, &QSlider::valueChanged, this, [this](int value) { Qi::ui.pop.y = value; Qi::popText->setPosition(Qi::ui.pop.x, Qi::ui.pop.y); Qi::popText->Show("提示框位置"); });
	connect(ui.disply_size_slider, &QSlider::valueChanged, this, [this](int value) { Qi::ui.pop.size = value; Qi::popText->setSize(Qi::ui.pop.size); Qi::popText->Show("提示框大小"); });
	connect(ui.disply_time_slider, &QSlider::valueChanged, this, [this](int value) { Qi::ui.pop.time = value; Qi::popText->Popup(Qi::ui.pop.time, "提示框时间"); });
}
void PopsUi::StyleGroup()
{
	setProperty(Prop::style_group, "frame");
	style_set_group(ui.title_widget, "title");
	style_set_group(ui.content_widget, "client");
	style_set_group(ui.title_close_button, "title-close_button");

	// text
	style_set_group(ui.enable_edit, "line_edit");
	style_set_group(ui.disable_edit, "line_edit");
	style_set_group(ui.window_on_edit, "line_edit");
	style_set_group(ui.window_off_edit, "line_edit");
	style_set_group(ui.click_on_edit, "line_edit");
	style_set_group(ui.click_off_edit, "line_edit");
	style_set_group(ui.switch_on_edit, "line_edit");
	style_set_group(ui.switch_off_edit, "line_edit");
	style_set_group(ui.down_on_edit, "line_edit");
	style_set_group(ui.down_off_edit, "line_edit");
	style_set_group(ui.up_on_edit, "line_edit");
	style_set_group(ui.up_off_edit, "line_edit");

	// sound
	style_set_group(ui.enable_sound_edit, "line_edit");
	style_set_group(ui.disable_sound_edit, "line_edit");
	style_set_group(ui.window_on_sound_edit, "line_edit");
	style_set_group(ui.window_off_sound_edit, "line_edit");
	style_set_group(ui.click_on_sound_edit, "line_edit");
	style_set_group(ui.click_off_sound_edit, "line_edit");
	style_set_group(ui.switch_on_sound_edit, "line_edit");
	style_set_group(ui.switch_off_sound_edit, "line_edit");
	style_set_group(ui.down_on_sound_edit, "line_edit");
	style_set_group(ui.down_off_sound_edit, "line_edit");
	style_set_group(ui.up_on_sound_edit, "line_edit");
	style_set_group(ui.up_off_sound_edit, "line_edit");
}
void PopsUi::LoadLanguage()
{
	lang_trans_t(ui.title_label);

	lang_trans_t(ui.customText_label);
	lang_trans_t(ui.type_label);
	lang_trans_t(ui.tip_label);
	lang_trans_t(ui.sound_label);
	lang_trans_t(ui.color_label);

	lang_trans_t(ui.enable_label);
	lang_trans_t(ui.disable_label);
	lang_trans_t(ui.window_on_label);
	lang_trans_t(ui.window_off_label);
	lang_trans_t(ui.click_on_label);
	lang_trans_t(ui.click_off_label);
	lang_trans_t(ui.switch_on_label);
	lang_trans_t(ui.switch_off_label);
	lang_trans_t(ui.down_on_label);
	lang_trans_t(ui.down_off_label);
	lang_trans_t(ui.up_on_label);
	lang_trans_t(ui.up_off_label);

	lang_trans_t(ui.disply_label);
	lang_trans_t(ui.disply_x_label);
	lang_trans_t(ui.disply_y_label);
	lang_trans_t(ui.disply_size_label);
	lang_trans_t(ui.disply_time_label);
}

void PopsUi::SetColor(const QColor& color, QPushButton* button)
{
	button->setStyleSheet(QString("border:1px solid black;background-color:rgb(") + QString::number(color.red()) + "," + QString::number(color.green()) + "," + QString::number(color.blue()) + ")");
}
void PopsUi::SelectColor(QiUi::PopTextInfo& p)
{
	QColorDialog cd(p.c, this);
	cd.setStyleSheet(QiUi::color_dialog_style);
	cd.exec();
	p.c = cd.currentColor();
}
void PopsUi::Update()
{
	ui.enable_edit->setText(Qi::ui.pop.qe.t);
	ui.disable_edit->setText(Qi::ui.pop.qd.t);
	ui.window_on_edit->setText(Qi::ui.pop.we.t);
	ui.window_off_edit->setText(Qi::ui.pop.wd.t);
	ui.click_on_edit->setText(Qi::ui.pop.qce.t);
	ui.click_off_edit->setText(Qi::ui.pop.qcd.t);
	ui.switch_on_edit->setText(Qi::ui.pop.swe.t);
	ui.switch_off_edit->setText(Qi::ui.pop.swd.t);
	ui.down_on_edit->setText(Qi::ui.pop.dwe.t);
	ui.down_off_edit->setText(Qi::ui.pop.dwd.t);
	ui.up_on_edit->setText(Qi::ui.pop.upe.t);
	ui.up_off_edit->setText(Qi::ui.pop.upd.t);

	ui.enable_sound_edit->setText(Qi::ui.pop.qe.s);
	ui.disable_sound_edit->setText(Qi::ui.pop.qd.s);
	ui.window_on_sound_edit->setText(Qi::ui.pop.we.s);
	ui.window_off_sound_edit->setText(Qi::ui.pop.wd.s);
	ui.click_on_sound_edit->setText(Qi::ui.pop.qce.s);
	ui.click_off_sound_edit->setText(Qi::ui.pop.qcd.s);
	ui.switch_on_sound_edit->setText(Qi::ui.pop.swe.s);
	ui.switch_off_sound_edit->setText(Qi::ui.pop.swd.s);
	ui.down_on_sound_edit->setText(Qi::ui.pop.dwe.s);
	ui.down_off_sound_edit->setText(Qi::ui.pop.dwd.s);
	ui.up_on_sound_edit->setText(Qi::ui.pop.upe.s);
	ui.up_off_sound_edit->setText(Qi::ui.pop.upd.s);

	SetColor(Qi::ui.pop.qe.c, ui.enable_button);
	SetColor(Qi::ui.pop.qd.c, ui.disable_button);
	SetColor(Qi::ui.pop.we.c, ui.window_on_button);
	SetColor(Qi::ui.pop.wd.c, ui.window_off_button);
	SetColor(Qi::ui.pop.qce.c, ui.click_on_button);
	SetColor(Qi::ui.pop.qcd.c, ui.click_off_button);
	SetColor(Qi::ui.pop.swe.c, ui.switch_on_button);
	SetColor(Qi::ui.pop.swd.c, ui.switch_off_button);
	SetColor(Qi::ui.pop.dwe.c, ui.down_on_button);
	SetColor(Qi::ui.pop.dwd.c, ui.down_off_button);
	SetColor(Qi::ui.pop.upe.c, ui.up_on_button);
	SetColor(Qi::ui.pop.upd.c, ui.up_off_button);

	ui.disply_x_slider->setValue(Qi::ui.pop.x);
	ui.disply_y_slider->setValue(Qi::ui.pop.y);
	ui.disply_size_slider->setValue(Qi::ui.pop.size);
	ui.disply_time_slider->setValue(Qi::ui.pop.time);
}

bool PopsUi::eventFilter(QObject* obj, QEvent* e)
{
	if (e->type() == QEvent::HoverEnter)
	{
		QiUi::PopTextInfo* p = nullptr;
		bool sound = false;
		bool qs = false;
		bool ws = false;
		bool qc = false;
		bool mc = false;
		bool pt = false;
		bool sz = false;
		bool tm = false;
		if (obj == ui.enable_edit) p = &Qi::ui.pop.qe, qs = true;
		else if (obj == ui.disable_edit) p = &Qi::ui.pop.qd, qs = true;
		else if (obj == ui.window_on_edit) p = &Qi::ui.pop.we, ws = true;
		else if (obj == ui.window_off_edit) p = &Qi::ui.pop.wd, ws = true;
		else if (obj == ui.click_on_edit) p = &Qi::ui.pop.qce, qc = true;
		else if (obj == ui.click_off_edit) p = &Qi::ui.pop.qcd, qc = true;
		else if (obj == ui.switch_on_edit) p = &Qi::ui.pop.swe, mc = true;
		else if (obj == ui.switch_off_edit) p = &Qi::ui.pop.swd, mc = true;
		else if (obj == ui.down_on_edit) p = &Qi::ui.pop.dwe, mc = true;
		else if (obj == ui.down_off_edit) p = &Qi::ui.pop.dwd, mc = true;
		else if (obj == ui.up_on_edit) p = &Qi::ui.pop.upe, mc = true;
		else if (obj == ui.up_off_edit) p = &Qi::ui.pop.upd, mc = true;

		else if (obj == ui.disply_x_slider) pt = true;
		else if (obj == ui.disply_y_slider) pt = true;
		else if (obj == ui.disply_size_slider) sz = true;
		else if (obj == ui.disply_time_slider) tm = true;

		else if (obj == ui.enable_sound_edit) p = &Qi::ui.pop.qe, sound = true;
		else if (obj == ui.disable_sound_edit) p = &Qi::ui.pop.qd, sound = true;
		else if (obj == ui.window_on_sound_edit) p = &Qi::ui.pop.we, sound = true;
		else if (obj == ui.window_off_sound_edit) p = &Qi::ui.pop.wd, sound = true;
		else if (obj == ui.click_on_sound_edit) p = &Qi::ui.pop.qce, sound = true;
		else if (obj == ui.click_off_sound_edit) p = &Qi::ui.pop.qcd, sound = true;
		else if (obj == ui.switch_on_sound_edit) p = &Qi::ui.pop.swe, sound = true;
		else if (obj == ui.switch_off_sound_edit) p = &Qi::ui.pop.swd, sound = true;
		else if (obj == ui.down_on_sound_edit) p = &Qi::ui.pop.dwe, sound = true;
		else if (obj == ui.down_off_sound_edit) p = &Qi::ui.pop.dwd, sound = true;
		else if (obj == ui.up_on_sound_edit) p = &Qi::ui.pop.upe, sound = true;
		else if (obj == ui.up_off_sound_edit) p = &Qi::ui.pop.upd, sound = true;

		if (sound)
		{
			QiFn::SoundPlay(p->s, false);
			Sleep(10);
		}
		else
		{
			if (qs) Qi::popText->Show(QiFn::ParseCustom(p->t, "(" + lang_trans("文件夹") + ")", ""), p->c);
			else if (ws) Qi::popText->Show(QiFn::ParseCustom(p->t, "(" + lang_trans("窗口名") + ")", ""), p->c);
			else if (qc) Qi::popText->Show(QiFn::ParseCustom(p->t, "(" + lang_trans("按键") + ")", ""), p->c);
			else if (mc) Qi::popText->Show(QiFn::ParseCustom(p->t, "(" + lang_trans("宏名称") + ")", "(1)"), p->c);

			else if (pt) Qi::popText->Show(lang_trans("提示框位置"));
			else if (sz) Qi::popText->Show(lang_trans("提示框大小"));
			else if (tm) Qi::popText->Popup(Qi::ui.pop.time, lang_trans("提示框时间"));
		}
	}
	else if (e->type() == QEvent::HoverLeave)
	{
		Qi::popText->Hide();
	}
	return QDialogFrameless::eventFilter(obj, e);
}
void PopsUi::showEvent(QShowEvent*)
{
	SetForegroundWindow((HWND)QWidget::winId());
}