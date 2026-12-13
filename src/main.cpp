#include <string>
#include <vector>

#include "ftxui/component/captured_mouse.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
#include "gd_parser.hpp"
#include "gd_versions.hpp"
#include "win_http.hpp"

using namespace ftxui;

int main() {
    auto screen = ScreenInteractive::Fullscreen();

    const auto& versions = get_gd_versions();
    std::vector<std::string> version_labels;
    for (const auto& v : versions) {
        version_labels.push_back(v.label);
    }
    int selected_version = 0;

    // Presets
    std::vector<std::string> preset_labels = {
        "Fetch Levels (getGJLevels)",
        "Daily / Weekly (getGJDailyLevel)",
        "Leaderboard (getGJScores)",
        "Account Login (loginGJAccount)",
        "Download Level (downloadGJLevel)"
    };
    int selected_preset = 0;

    // State variables
    std::string base_url = "http://localhost/database";
    std::string endpoint = "/getGJLevels21.php";
    std::string payload;
    std::string status_bar = "Ready. Pick a GD version and endpoint preset.";
    std::string raw_response = "(No request sent yet)";
    std::vector<std::string> parsed_lines = { "(Waiting for response...)" };

    auto rebuild_request = [&] {
        const auto& v = versions[selected_version];
        const std::string common = build_common_params(v);

        switch (selected_preset) {
        case 0:
            endpoint = "/getGJLevels21.php";
            payload = common + "&type=4&str=&diff=-&len=-&page=0&total=0&featured=0";
            break;
        case 1:
            endpoint = "/getGJDailyLevel.php";
            payload = common + "&weekly=0";
            break;
        case 2:
            endpoint = "/getGJScores20.php";
            payload = common + "&type=top&count=10";
            break;
        case 3:
            endpoint = "/accounts/loginGJAccount.php";
            if (v.is_2_1) {
                payload = "udid=S15211111111111111111111111111111111111&userName=Player&gjp=XOR_GJP_HERE&secret=Wmfv3899gc9";
            }
            else {
                payload = "udid=S15211111111111111111111111111111111111&userName=Player&gjp2=SHA1_GJP2_HERE&secret=Wmfv3899gc9";
            }
            break;
        case 4:
            endpoint = "/downloadGJLevel22.php";
            payload = common + "&levelID=1&inc=1&extras=0";
            break;
        }
        };

    rebuild_request();

    // UI Components
    MenuOption version_opt;
    version_opt.on_change = rebuild_request;
    auto version_menu = Menu(&version_labels, &selected_version, version_opt);

    MenuOption preset_opt;
    preset_opt.on_change = rebuild_request;
    auto preset_menu = Menu(&preset_labels, &selected_preset, preset_opt);

    auto input_base_url = Input(&base_url, "http://localhost/database");
    auto input_endpoint = Input(&endpoint, "/getGJLevels21.php");
    auto input_payload = Input(&payload, "POST body...");

    auto execute_request = [&] {
        std::string clean_base = base_url;
        if (!clean_base.empty() && clean_base.back() == '/') clean_base.pop_back();
        std::string full_url = clean_base + endpoint;

        long http_code = 0;
        raw_response = send_gd_post(full_url, payload, http_code);
        parsed_lines = parse_gd_response_lines(raw_response);
        status_bar = "[" + versions[selected_version].label + "] POST " + full_url + " -> HTTP " + std::to_string(http_code);
        };

    auto send_btn = Button(" [ Send POST Request ] ", execute_request, ButtonOption::Animated(Color::Green));
    auto quit_btn = Button(" [ Quit ] ", screen.ExitLoopClosure(), ButtonOption::Animated(Color::Red));

    int parsed_scroll = 0;
    auto parsed_menu = Menu(&parsed_lines, &parsed_scroll);

    auto layout = Container::Vertical({
        Container::Horizontal({
            version_menu,
            preset_menu,
            Container::Vertical({
                input_base_url,
                input_endpoint,
                input_payload,
                Container::Horizontal({send_btn, quit_btn})
            })
        }),
        parsed_menu
        });

    auto renderer = Renderer(layout, [&] {
        const auto& active_v = versions[selected_version];
        Elements raw_elements;
        for (const auto& line : split(raw_response, '\n')) {
            raw_elements.push_back(paragraph(line));
        }

        return vbox({
            // Header
            hbox({
                text(" GDPS Mock Client TUI ") | bold | color(Color::Cyan),
                text(" | Mocking: " + active_v.label +
                     " (gv=" + std::to_string(active_v.gameVersion) +
                     ", bv=" + std::to_string(active_v.binaryVersion) + ") ") | color(Color::White),
                filler(),
                text(status_bar) | color(Color::Yellow)
            }) | border,

                // Top Panel: Version Selector + Presets + Request Config
                hbox({
                    vbox({
                        text(" Client Version ") | bold | color(Color::Cyan),
                        separator(),
                        version_menu->Render()
                    }) | border | size(WIDTH, EQUAL, 22),

                    vbox({
                        text(" Endpoint Presets ") | bold,
                        separator(),
                        preset_menu->Render()
                    }) | border | size(WIDTH, EQUAL, 34),

                    vbox({
                        hbox({text(" Base URL : ") | bold, input_base_url->Render()}),
                        hbox({text(" Endpoint : ") | bold, input_endpoint->Render()}),
                        hbox({text(" Payload  : ") | bold, input_payload->Render()}),
                        separator(),
                        hbox({send_btn->Render(), text(" "), quit_btn->Render()})
                    }) | border | flex
                }),

                // Bottom Split Pane: Raw vs Parsed Response
                hbox({
                    vbox({
                        text(" Raw PHP Response ") | bold | color(Color::Green),
                        separator(),
                        vbox(std::move(raw_elements)) | vscroll_indicator | frame | flex
                    }) | border | flex,

                    vbox({
                        text(" Parsed GD Key-Value Tree ") | bold | color(Color::Magenta),
                        separator(),
                        parsed_menu->Render() | vscroll_indicator | frame | flex
                    }) | border | flex
                }) | flex
            });
        });

    screen.Loop(renderer);
    return 0;
}
