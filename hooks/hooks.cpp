#include "hooks.h"

#include "handles/wndproc.h"
#include "handles/d3d9/present.h"
#include "handles/d3d9/reset.h"
#include "handles/html_panel/load_url.h"
#include "handles/html_panel/paint.h"
#include "handles/client_mode_shared/override_view.h"
#include "handles/net_channel/send_datagram.h"
#include "handles/net_channel/send_net_msg.h"
#include "handles/panel/paint_traverse.h"
#include "handles/hl_client/create_move.h"
#include "handles/hl_client/write_user_cmd_delta_to_buffer.h"
#include "handles/hl_client/frame_stage_notify.h"
#include "handles/view_render/render_view.h"
#include "handles/view_render/read_pixels.h"
#include "handles/model_render/draw_model_execute.h"
#include "handles/prediction/run_command.h"
#include "handles/multiplayer_anim_state/update.h"
#include "handles/lua_interface/run_string_ex.h"
#include "handles/engine_client/set_view_angles.h"

void hooks::initialize()
{
    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::panel, 41), &handles::paint_traverse, (LPVOID*)&handles::originals::paint_traverse))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::hl_client, 21), &handles::create_move, (LPVOID*)&handles::originals::create_move))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::hl_client, 23), &handles::write_user_cmd_delta_to_buffer, (LPVOID*)&handles::originals::write_user_cmd_delta_to_buffer))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::hl_client, 35), &handles::frame_stage_notify, (LPVOID*)&handles::originals::frame_stage_notify))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::engine, 20), &handles::set_view_angles, (LPVOID*)&handles::originals::set_view_angles))
        throw;
    //

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::view_render, 6), &handles::render_view, (LPVOID*)&handles::originals::render_view))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::model_render, 20), &handles::draw_model_execute, (LPVOID*)&handles::originals::draw_model_execute))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::prediction, 17), &handles::run_command, (LPVOID*)&handles::originals::run_command))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::get_virtual((PVOID**)interfaces::client_mode_shared, 16), &handles::override_view, (LPVOID*)&handles::originals::override_view))
        throw;
    //
    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("gameoverlayrenderer64.dll"), xorstr("48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 54 41 56 41 57 48 81 EC ? ? ? ? 4C 8B A4 24 ? ? ? ?")), &handles::present, (LPVOID*)&handles::originals::present))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("gameoverlayrenderer64.dll"), xorstr("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC 50 48 8B F2 48 8B F9 48 8B D1")), &handles::reset, (LPVOID*)&handles::originals::reset))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::relative_to_absolute((uintptr_t)memory::pattern_scanner(xorstr("menusystem.dll"), xorstr("E8 ? ? ? ? EB 17 48 8B 0D ? ? ? ?")), 1, 5), &handles::html_panel_load_url, (LPVOID*)&handles::originals::html_panel_load_url))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("menusystem.dll"), xorstr("40 57 48 83 EC 40 48 8B F9")), &handles::html_panel_paint, (LPVOID*)&handles::originals::html_panel_paint))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("client.dll"), xorstr("48 89 5C 24 ? 57 48 83 EC 50 48 8B B9 ? ? ? ? 48 8B D9 0F 29 74 24 ? 0F 28 F2 0F 29")), &handles::multiplayer_anim_state_update, (LPVOID*)&handles::originals::multiplayer_anim_state_update))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("lua_shared.dll"), xorstr("40 55 53 56 57 41 54 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC B0 01 00 00")), &handles::run_string_ex, (LPVOID*)&handles::originals::run_string_ex))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("engine.dll"), xorstr("48 89 5C 24 ? 48 89 6C 24 ? 48 89 7C 24 ? 41 56 48 83 EC 20 48 8B D9 45 0F B6 F1")), &handles::send_net_msg, (LPVOID*)&handles::originals::send_net_msg))
        throw;

    if (!min_hook.create_hook((LPVOID)memory::pattern_scanner(xorstr("materialsystem.dll"), xorstr("48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 41 56 41 57 48 83 EC 40 83 B9")), &handles::read_pixels, (LPVOID*)&handles::originals::read_pixels))
        throw;

    if (!min_hook.enable_hook())
        throw;

    handles::originals::wndproc = (WNDPROC)SetWindowLongPtrW(interfaces::window, GWLP_WNDPROC, (LONG_PTR)handles::wndproc);
}

void hooks::shutdown()
{
    min_hook.remove_all_hooks();

    SetWindowLongPtrW(interfaces::window, GWLP_WNDPROC, (LONG_PTR)handles::originals::wndproc);

    if (globals::overlay_popup_panel)
    {
        interfaces::panel->set_key_board_input_enabled(globals::overlay_popup_panel, false);
        interfaces::panel->set_mouse_input_enabled(globals::overlay_popup_panel, false);
    }

    fakelags::apply(true);

    //https://api.facepunch.com/api/public/manifest?public_key=RWsOQQrO860EaGY3qPsSsBQSev3gNO0KrcF3kv4Rl5frjE9OuUKQgAsRutxMZ4aU
    const char* script = xorstr(R"(
    UpdateNewsList([
      {
        "Date": "2025-07-23T15:00:00",
        "ShortName": "july-2025-update",
        "Title": "July 2025 Update",
        "HeaderImage": "https://files.facepunch.com/rubat/2025/July22-1566-OrneryKangaroo.jpg",
        "SummaryHtml": "New game assets, and many, many other improvements.",
        "Url": "https://gmod.facepunch.com/blog/july-2025-update/",
        "Tags": "Update"
      },
      {
        "Date": "2025-05-09T03:12:00",
        "ShortName": "may-2025-patch",
        "Title": "May 2025 Patch",
        "HeaderImage": "https://files.facepunch.com/rubat/2025/May09-1347-HairyMudpuppy.png",
        "SummaryHtml": "Stability/security patch",
        "Url": "https://gmod.facepunch.com/blog/may-2025-patch/",
        "Tags": "Update"
      },
      {
        "Date": "2025-04-30T03:42:00",
        "ShortName": "april-2025-patch",
        "Title": "April 2025 Patch",
        "HeaderImage": "https://files.facepunch.com/rubat/2025/May02-1336-OutlandishAntelopegroundsquirrel.png",
        "SummaryHtml": "A small patch",
        "Url": "https://gmod.facepunch.com/blog/april-2025-patch/",
        "Tags": "update"
      },
      {
        "Date": "2025-03-26T03:00:00",
        "ShortName": "march-2025-update",
        "Title": "March 2025 Update",
        "HeaderImage": "https://files.facepunch.com/rubat/2025/March26-1211-BlueDuiker.jpg",
        "SummaryHtml": "Shaders, new content and many other improvements.",
        "Url": "https://gmod.facepunch.com/blog/march-2025-update/",
        "Tags": "Update"
      },
      {
        "Date": "2024-10-29T03:00:00",
        "ShortName": "october-2024-update",
        "Title": "October 2024 Update",
        "HeaderImage": "https://files.facepunch.com/rubat/2024/October28-698-PracticalAmericanquarterhorse.jpg",
        "SummaryHtml": "Optimizations, Half-Life 2 animation fixes, and more.",
        "Url": "https://gmod.facepunch.com/blog/october-2024-update/",
        "Tags": "update"
      }
    ], false);
    )");

    utilities::run_javascript(globals::menu_panel, script);
}