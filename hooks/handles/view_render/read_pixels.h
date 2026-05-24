void __fastcall hooks::handles::read_pixels(c_mat_render_context* self, int x, int y, int width, int height, unsigned char* data, image_format_t image_format)
{
    //menu::console::log(xorstr("Found ReadPixel"));
    //menu::console::log(std::to_string(interfaces::render_capture_addr));
    //menu::console::log(std::to_string((uintptr_t)_ReturnAddress()));
    //Bebragrad crash ( need reset gmod ) 
    if (true) //(interfaces::render_capture_addr == (uintptr_t)_ReturnAddress())
    {
        if (interfaces::engine->is_in_game() && interfaces::engine->is_connected())
        {
            if (!globals::is_taking_screenshot)
            {
                i_texture* render_texture = nullptr;
                self->copy_render_target_to_texture(render_texture);
                self->begin_render();
                {
                    globals::is_taking_screenshot = true;
                    {
                        menu::console::log(xorstr("Detected screengrab"));
                        miscellaneous::show_toast(xorstr("Detected screengrab"), 4.0f);
                        originals::render_view(interfaces::view_render, globals::last_clear_view, view_clear_color | view_clear_depth, renderview_drawhud | renderview_drawviewmodel);
                        originals::read_pixels(self, x, y, width, height, data, image_format);
                    }
                }
                self->end_render();
                self->release_render_data();

                self->set_render_target(render_texture);

                return;
            }
        }
    }

    originals::read_pixels(self, x, y, width, height, data, image_format);
}