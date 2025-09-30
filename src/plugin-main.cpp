/*
KDE Keybinds for OBS Studio
Copyright (C) 2025 Exterminate

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#include <obs-module.h>
#include <obs-frontend-api.h>
#include <QAction>
#include <KGlobalAccel>

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE(PLUGIN_NAME, "en-US")

static QAction *actionSaveReplay = nullptr;

bool obs_module_load()
{
	actionSaveReplay = new QAction();
	actionSaveReplay->setProperty("componentName", QStringLiteral("com.obsproject.Studio"));
	actionSaveReplay->setProperty("componentDisplayName", QStringLiteral("OBS Studio"));
	actionSaveReplay->setObjectName(QStringLiteral("obs_replay_buffer_save"));
	actionSaveReplay->setText(QStringLiteral("Save Replay"));

	// Set a default shortcut (user can change via KDE settings)
	KGlobalAccel::self()->setDefaultShortcut(actionSaveReplay, {QKeySequence(Qt::Key_F3)});
	KGlobalAccel::self()->setShortcut(actionSaveReplay, {QKeySequence(Qt::Key_F3)});

	QObject::connect(actionSaveReplay, &QAction::triggered, [] {
	    obs_frontend_replay_buffer_save();
	});

	return true;
}

void obs_module_unload()
{
	// Clean up
	delete actionSaveReplay;
	actionSaveReplay = nullptr;
}
