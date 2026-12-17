/**************************************************************************/
/*  project_list.h                                                        */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#pragma once

#include "core/io/config_file.h"
#include "scene/gui/box_container.h"
#include "scene/gui/label.h"
#include "scene/gui/scroll_container.h"

class AcceptDialog;
class Button;
class HFlowContainer;
class PopupMenu;
class ProjectList;
class TextureButton;
class TextureRect;

class ProjectListItem : public HBoxContainer {
	GDCLASS(ProjectListItem, HBoxContainer)

	VBoxContainer *main_vbox = nullptr;
	TextureButton *favorite_button = nullptr;
	Button *explore_button = nullptr;

	TextureRect *project_icon = nullptr;
	Label *project_title_label = nullptr;
	Label *project_path_label = nullptr;
	Label *last_edited_info_label = nullptr;
	Label *project_version_label = nullptr;
	TextureRect *project_unsupported_features_rect = nullptr;
	TextureRect *project_different_version_rect = nullptr;
	HFlowContainer *tag_container = nullptr;
	Button *touch_menu_button = nullptr;

	Color favorite_focus_color;

	bool icon_needs_reload = true;
	bool is_selected = false;
	bool is_focus_hidden = false;
	bool is_hovering = false;
	String project_title;
	String project_description;
	String project_version;
	PackedStringArray tags;
	String tag_sort_string;
	String project_path;
	PackedStringArray unsupported_features;
	uint64_t last_edited = 0;
	bool favorite = false;
	bool grayed = false;
	bool missing = false;

	enum class VersionMatchType {
		PROJECT_USES_SAME,
		PROJECT_USES_OLDER_MAJOR,
		PROJECT_USES_OLDER_MINOR,
		PROJECT_USES_NEWER_MAJOR,
		PROJECT_USES_NEWER_MINOR,
	};

	VersionMatchType version_match_type = VersionMatchType::PROJECT_USES_SAME;

	void _update_favorite_button_focus_color();
	void _favorite_button_pressed();
	void _explore_button_pressed();
	void _request_menu();
	void _tag_pressed(const String &p_tag);

	void _update_title_label();

	ProjectList *get_list() const;

	void _accessibility_action_open(const Variant &p_data);
	void _accessibility_action_scroll_into_view(const Variant &p_data);
	void _accessibility_action_focus(const Variant &p_data);
	void _accessibility_action_blur(const Variant &p_data);

private:
	// Caches for resizing project titles.

	int title_fullsize_cache = 0;
	int tag_size_cache = 0;

protected:
	void _notification(int p_what);
	static void _bind_methods();

public:
	String main_scene;
	String icon_path;
	bool recovery_mode = false;
	int config_version = 0;

	void set_project_title(const String &p_title);
	String get_project_title() const { return project_title_label->get_text(); }

	void set_project_path(const String &p_path);
	String get_project_path() const { return project_path; }

	void set_tags(const PackedStringArray &p_tags);
	PackedStringArray get_tags() const { return tags; }

	void set_project_description(const String &p_description);
	String get_project_description() const { return project_description; }

	void set_project_version(const String &p_version);
	String get_project_version() const { return project_version; }

	void set_last_edited(uint64_t p_last_edited);
	uint64_t get_last_edited() const { return last_edited; }
	String get_last_edited_string() const;

	void set_favorite(bool p_favorite);
	bool is_favorite() const { return favorite; }

	void set_missing(bool p_missing);
	bool is_missing() const { return missing; }

	void set_grayed(bool p_grayed);
	bool is_grayed() const { return grayed; }

	void set_unsupported_features(PackedStringArray p_features);
	PackedStringArray get_unsupported_features() const { return unsupported_features; }

	bool should_load_project_icon() const { return icon_needs_reload; }
	void load_project_icon();

	String get_tag_sort_string() const { return tag_sort_string; }

	void update_translatable_fields();

	bool is_older_version() const { return version_match_type == VersionMatchType::PROJECT_USES_OLDER_MAJOR || version_match_type == VersionMatchType::PROJECT_USES_OLDER_MINOR; }
	void set_selected(bool p_selected, bool p_hide_focus = false);

	void set_project_title_autowrap();

	void resize_project_title(const int p_title_size);

	ProjectListItem();
};

class ProjectList : public ScrollContainer {
	GDCLASS(ProjectList, ScrollContainer)

	friend class ProjectManager;

public:
	enum FilterOption {
		EDIT_DATE,
		NAME,
		PATH,
		TAGS,
	};

	enum MenuOption {
		MENU_EDIT,
		MENU_EDIT_VERBOSE,
		MENU_EDIT_RECOVERY,
		MENU_RUN,
		MENU_SHOW_IN_FILE_MANAGER,
		MENU_COPY_PATH,
		MENU_RENAME,
		MENU_MANAGE_TAGS,
		MENU_DUPLICATE,
		MENU_REMOVE,
	};

	int title_size_cache = 0;
	int window_size_cache = 0;

private:
	String _config_path;
	ConfigFile _config;

	LocalVector<ProjectListItem *> _projects;
	static inline HashMap<String, int> modified_time_cache;

	unsigned int _icon_load_index = 0;

	String _search_term;
	FilterOption _order_option = FilterOption::EDIT_DATE;
	HashSet<String> _selected_project_paths;
	String _last_clicked; // Project key

	VBoxContainer *project_list_vbox = nullptr;
	PopupMenu *project_context_menu = nullptr;

	// Projects scan.

	struct ScanData {
		Thread *thread = nullptr;
		PackedStringArray paths_to_scan;
		List<String> found_projects;
		SafeFlag scan_in_progress;
	};
	ScanData *scan_data = nullptr;
	AcceptDialog *scan_progress = nullptr;

	static void _scan_thread(void *p_scan_data);
	void _scan_finished();

	// Initialization & loading.

	void _migrate_config();

	static ProjectListItem *load_project_data(const String &p_property_key, bool p_favorite);
	void _update_icons_async();

	// Project list updates.

	static void _scan_folder_recursive(const String &p_path, List<String> *r_projects, const SafeFlag &p_scan_active);

	// Project list items.

	void _toggle_project(int p_index);
	void _remove_project(int p_index, bool p_update_settings);

	void _list_item_input(const Ref<InputEvent> &p_ev, Control *p_hb);
	void _on_favorite_pressed(Node *p_hb);
	void _on_explore_pressed(const String &p_path);

	void _open_menu(const Vector2 &p_at, Control *p_hb);
	void _menu_option(int p_option);
	void _update_menu_icons();

	// Project list selection.

	void _clear_project_selection();
	void _select_project_nocheck(int p_index, bool p_hide_focus = false);
	void _deselect_project_nocheck(int p_index);
	void _select_project_range(int p_begin, int p_end);

	// Global menu integration.

	void _global_menu_new_window(const Variant &p_tag);
	void _global_menu_open_project(const Variant &p_tag);

protected:
	void _notification(int p_what);
	static void _bind_methods();

public:
	static inline const char *SIGNAL_LIST_CHANGED = "list_changed";
	static inline const char *SIGNAL_SELECTION_CHANGED = "selection_changed";
	static inline const char *SIGNAL_PROJECT_ASK_OPEN = "project_ask_open";
	static inline const char *SIGNAL_MENU_OPTION_SELECTED = "menu_option_selected";

	static bool project_feature_looks_like_version(const String &p_feature);

	bool project_opening_initiated = false;

	// Initialization & loading.

	void save_config();

	// Project list updates.

	void load_project_list();
	void sort_projects();
	int get_project_count() const;

	void find_projects(const String &p_path);
	void find_projects_multiple(const PackedStringArray &p_paths);

	// Project list items.

	void add_project(const String &p_dir_path, bool p_favorite, bool p_sort_projects = true, bool p_check_duplicate = true);
	void set_project_version(const String &p_project_path, int version);
	int refresh_project(const String &dir_path);
	void ensure_project_visible(int p_index);
	int get_index(const ProjectListItem *p_item) const;

	// Project list selection.

	void select_project(int p_index, bool p_hide_focus = false);
	void deselect_project(int p_index);
	void select_first_visible_project();
	void select_all_visible_projects();
	void deselect_all_visible_projects();
	LocalVector<ProjectListItem *> get_selected_projects() const;
	const HashSet<String> &get_selected_project_keys() const;
	int get_single_selected_index() const;
	void erase_selected_projects(bool p_delete_project_contents);

	// Resize project titles.

	void resize_project_titles();

	// Missing projects.

	bool is_any_project_missing() const;
	void erase_missing_projects();

	// Project list sorting and filtering.

	void set_search_term(String p_search_term);
	void add_search_tag(const String &p_tag);
	void set_order_option(int p_option, bool p_save);

	// Global menu integration.

	void update_dock_menu();

	ProjectList();
};
