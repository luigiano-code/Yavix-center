import subprocess
import gi
gi.require_version("Gtk", "4.0")
from gi.repository import Gtk, Gio, GLib 

class ProductivityPage(Gtk.Box):

    def __init__(self):
        super().__init__(orientation=Gtk.Orientation.VERTICAL, spacing=20)
        self.set_margin_top(50)
        self.set_margin_bottom(50)
        self.set_margin_start(50)
        self.set_margin_end(50
)
        self.enter_mode_btn = Gtk.Button(label="Change wallpaper")
        self.enter_mode_btn.set_halign(Gtk.Align.CENTER)
        self.enter_mode_btn.set_size_request(200, 50)
        self.enter_mode_btn.connect("clicked", self.on_enter_mode_clicked)
        self.append(self.enter_mode_btn)

        self.back_btn = Gtk.Button(label="Back")
        self.back_btn.set_halign(Gtk.Align.CENTER)
        self.back_btn.set_size_request(200, 50)
        self.append(self.back_btn)

    def on_enter_mode_clicked(self, button):
        file_dialog = Gtk.FileDialog()
        file_dialog.set_title("Select a JPG photo")

        filter_jpg = Gtk.FileFilter()
        filter_jpg.set_name("jpg Images")
        filter_jpg.add_pattern("*.jpg")

        filters = Gio.ListStore.new(Gtk.FileFilter)
        filters.append(filter_jpg)
        
        file_dialog.set_filters(filters)
        file_dialog.set_default_filter(filter_jpg)

        parent_window = self.get_root()

        file_dialog.open(parent_window, None, self.on_file_selected)

    def on_file_selected(self, dialog, result):
        selected_file = dialog.open_finish(result)
        if selected_file:
            file_path = selected_file.get_path()
            subprocess.run(["pkexec", "cp", "-f", file_path, "/etc/xdg/hypr/background.jpg"])
            subprocess.run(["awww", "img", "/etc/xdg/hypr/background.jpg"])
