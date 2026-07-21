import os
import shutil
import gi
import subprocess
gi.require_version('Gtk', '4.0')
from gi.repository import Gtk

class ThemePage(Gtk.Box):

    def __init__(self):
        super().__init__(orientation=Gtk.Orientation.VERTICAL, spacing=20)
        self.set_margin_top(50)
        self.set_margin_bottom(50)
        self.set_margin_start(50)
        self.set_margin_end(50)

        self.back_btn = Gtk.Button(label="Back")
        self.back_btn.set_halign(Gtk.Align.CENTER)
        self.back_btn.set_size_request(200, 50)
        self.back_btn.add_css_class("suggested-action")
        self.append(self.back_btn)

        self.load_theme_buttons()

    def load_theme_buttons(self):
        themes_dir = "/usr/share/yavix-themes"

        if not os.path.exists(themes_dir):
            label = Gtk.Label(label=f"Folder '{themes_dir}' nie istnieje.")
            self.append(label)
            return

        try:
            folders = [
                d for d in os.listdir(themes_dir) 
                if os.path.isdir(os.path.join(themes_dir, d))
            ]
        except PermissionError:
            label = Gtk.Label(label="Brak uprawnień do odczytu folderu motywów.")
            self.append(label)
            return

        if not folders:
            label = Gtk.Label(label=f"Brak folderów motywów w '{themes_dir}'")
            self.append(label)
            return

        for folder_name in folders:
            display_name = folder_name.replace("-", " ")

            btn = Gtk.Button(label=display_name)
            btn.set_halign(Gtk.Align.CENTER)
            btn.set_size_request(200, 40)

            btn.connect("clicked", self.on_theme_selected, folder_name)

            self.append(btn)

    def on_theme_selected(self, button, folder_name):
        cmd = f"pkexec cp -rf /usr/share/yavix-themes/{folder_name}/* ~/.config"
        subprocess.run(cmd, shell=True)
        subprocess.run(["systemctl", "--user", "restart", "plasma-plasmashell"]) 
