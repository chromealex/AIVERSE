namespace nemi::ui{
struct UiNodeInfo {
    std::string role;        // button, link, checkbox, radio, slider, textbox, combobox, heading, image, text, ...
    std::string name;        // accessible name
    std::string value;       // text field contents, slider value, chosen option
    std::string description; // aria-describedby text, read last ("Off, button, Screen reader")
    bool checkable = false, checked = false, disabled = false, password = false;
    int level = 0;           // heading level 1..6
};

struct Words { const char* role; const char* en; const char* ru; };
constexpr Words kRoles[] = {
    {"button", "button", "кнопка"}, {"link", "link", "ссылка"}, {"checkbox", "checkbox", "флажок"},
    {"radio", "radio button", "переключатель"}, {"slider", "slider", "ползунок"}, {"textbox", "edit text", "поле ввода"},
    {"combobox", "list", "список"}, {"option", "option", "вариант"}, {"heading", "heading", "заголовок"},
    {"image", "image", "изображение"}, {"tab", "tab", "вкладка"}, {"menuitem", "menu item", "пункт меню"},
    {"dialog", "dialog", "окно"}, {"progressbar", "progress", "индикатор"}, {"switch", "switch", "выключатель"},
};
bool ru(std::string_view lang) { return lang.substr(0, 2) == "ru"; }

std::string collapse(const std::string& s) {
    std::string out;
    bool space = false;
    for (char c : s) {
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r') { space = !out.empty(); continue; }
        if (space) out += ' ';
        space = false;
        out += c;
    }
    return out;
}
std::string roleWord(std::string_view role, std::string_view lang) {
    for (const auto& w : kRoles) if (role == w.role) return ru(lang) ? w.ru : w.en;
    return {};
}

std::string describeNode(const UiNodeInfo& n, std::string_view lang) {
    const bool r = ru(lang);
    std::string out = n.name;
    auto add = [&](const std::string& s) { if (s.empty()) return; if (!out.empty()) out += ", "; out += s; };
    std::string role = roleWord(n.role, lang);
    if (n.role == "heading" && n.level > 0) role += " " + std::to_string(n.level);
    add(role);
    if (n.checkable) add(n.checked ? (r ? "отмечен" : "checked") : (r ? "не отмечен" : "not checked"));
    if (n.password) add(n.value.empty() ? std::string() : (r ? "скрытый текст" : "hidden text"));
    else if (!n.value.empty() && n.value != n.name) add(n.value);
    if (n.disabled) add(r ? "недоступно" : "unavailable");
    add(n.description);
    return out;
}

}
