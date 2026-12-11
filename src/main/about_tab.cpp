// Settings > About: the version, who made it (with a link to their GitHub),
// the credits and the licenses. Links open in the system's browser.

#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#include "SDL.h"
#else
#include "SDL2/SDL.h"
#endif

#include "recompui/config.h"
#include "elements/ui_button.h"
#include "elements/ui_container.h"
#include "elements/ui_label.h"

namespace {
    using namespace recompui;

    const std::string author_url = "https://github.com/wootbeer";
    const std::string project_url = "https://github.com/wootbeer/dinotale";

    struct Credit {
        std::string name;
        std::string what;
        std::string url;
    };

    const std::vector<Credit> credits = {
        { "N64Recomp and N64ModernRuntime", "by Mr-Wiseguy and contributors, which this port is built with",
          "https://github.com/N64Recomp" },
        { "RT64", "by Dario and contributors, the renderer", "https://github.com/rt64/rt64" },
        { "RecompFrontend", "by the N64Recomp contributors, the launcher, menus and input",
          "https://github.com/N64Recomp/RecompFrontend" },
        { "Yoshi's Story decompilation", "by decompals, whose ROM layout, symbol names and overlay loader research "
          "this project builds on", "https://github.com/decompals/yoshis-story" },
        { "splat, spimdisasm and rabbitizer", "by ethteck, Decompollaborate and contributors, used to find the "
          "game's functions", "https://github.com/ethteck/splat" },
        { "lsfg-vk", "by PancakeTAS, the frame generation passes behind Lossless Scaling support (MIT)",
          "https://github.com/PancakeTAS/lsfg-vk" },
        { "DXVK", "by Philip Rebohle and contributors, its shader compiler (zlib)",
          "https://github.com/doitsujin/dxvk" },
        { "Screen filters", "ported from the libretro shaders: crt-lottes by Timothy Lottes, LCD3x by Gigaherz, "
          "xBR and xBRZ by Hyllian (xBRZ by Zenju), HQ2x by Lior Halphon", "https://github.com/libretro/glsl-shaders" },
    };

    Label *text(ContextId context, Element *parent, const std::string &value, theme::Typography typography,
        theme::color color = theme::color::Text) {
        Label *label = context.create_element<Label>(parent, value, typography);
        label->set_color(color);
        label->set_white_space(WhiteSpace::Preline);
        return label;
    }

    void link_button(ContextId context, Element *parent, const std::string &label, const std::string &url, float min_width = 0.0f) {
        Button *button = context.create_element<Button>(parent, label, ButtonStyle::Secondary, ButtonSize::Small);
        if (min_width > 0.0f) {
            button->set_min_width(min_width);
        }
        button->add_pressed_callback([url] {
            SDL_OpenURL(url.c_str());
        });
    }

    Element *row(ContextId context, Element *parent) {
        Element *r = context.create_element<Container>(parent, FlexDirection::Row, JustifyContent::FlexStart);
        r->set_gap(16.0f);
        r->set_align_items(AlignItems::Center);
        r->set_as_navigation_container(NavigationType::Horizontal);
        return r;
    }

    void create_contents(const std::string &version, ContextId context, Element *parent) {
        Element *column = context.create_element<Container>(parent, FlexDirection::Column, JustifyContent::FlexStart);
        column->set_padding(24.0f);
        column->set_gap(12.0f);
        column->set_width(100.0f, Unit::Percent);
        column->set_height(100.0f, Unit::Percent);
        column->set_overflow_y(Overflow::Auto);
        column->set_as_navigation_container(NavigationType::Vertical);

        text(context, column, "DinoTale " + version, theme::Typography::Header2);
        text(context, column, "A PC port of Yoshi's Story (Nintendo 64), made by recompiling the game.",
            theme::Typography::Body);

        Element *author = row(context, column);
        text(context, author, "By wootbeer", theme::Typography::LabelLG);
        link_button(context, author, "wootbeer on GitHub", author_url, 330.0f);
        link_button(context, author, "Project page and issues", project_url, 400.0f);

        text(context, column, "Credits", theme::Typography::Header3);
        for (const Credit &credit : credits) {
            Element *line = row(context, column);
            link_button(context, line, credit.name, credit.url);
            text(context, line, credit.what, theme::Typography::Body, theme::color::TextDim);
        }

        text(context, column, "License", theme::Typography::Header3);
        text(context, column,
            "DinoTale's own code is GPL-3.0 (COPYING). The libraries' and filters' licenses are in the licenses "
            "folder that comes with the game.\n"
            "Yoshi's Story is the property of Nintendo. DinoTale isn't made, endorsed or supported by Nintendo, "
            "and doesn't include the game: it needs your own copy of the ROM.",
            theme::Typography::Body, theme::color::TextDim);
    }
}

void dinotale_add_about_tab(const std::string &version) {
    recompui::config::create_tab("About", "about", [version](ContextId context, Element *parent) {
        create_contents(version, context, parent);
    });
}
