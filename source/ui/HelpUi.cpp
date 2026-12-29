#include "HelpUi.h"
HelpUi::HelpUi()
{
	ui.setupUi(this);
	connect(ui.title_close_button, &QPushButton::clicked, this, [this] { hide(); });
	StyleGroup();
}

void HelpUi::StyleGroup()
{
	setProperty(Prop::style_group, "frame");
	style_set_group(ui.title_widget, "title");
	style_set_group(ui.content_widget, "client");
	style_set_group(ui.title_close_button, "title-close_button");
	style_set_group(ui.toolBox, "ltab_widget");
}

void HelpUi::showEvent(QShowEvent*)
{
	SetForegroundWindow((HWND)QWidget::winId());
}