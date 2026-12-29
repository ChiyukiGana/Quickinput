#include "UpdateUi.h"
UpdateUi::UpdateUi(const QString& version, const QString& content)
{
	ui.setupUi(this);
	StyleGroup();
	ui.version_label->setText(version);
	ui.content_label->setText(content);
	connect(ui.title_close_button, &QPushButton::clicked, this, [this](bool) { close(); });
	move(Qi::widget.main->pos());
	exec();
}

void UpdateUi::StyleGroup()
{
	setProperty(Prop::style_group, "frame");
	style_set_group(ui.title_widget, "title");
	style_set_group(ui.content_widget, "client");
}