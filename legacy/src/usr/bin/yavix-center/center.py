#!/usr/bin/env python3

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Adw", "1")
from gi.repository import Gtk, Adw, GLib
import sys


from main_page import MainPage
from updater_page import UpdaterPage
from cleaner_page import CleanerPage
from driver_page import DriverPage
from productivity_page import ProductivityPage
from theme_page import ThemePage

class MainWindow(Gtk.ApplicationWindow):
    def __init__(self, app):
        super().__init__(application=app)
        self.stack = Gtk.Stack()
        self.stack.set_transition_type(Gtk.StackTransitionType.SLIDE_LEFT_RIGHT)
        self.stack.set_transition_duration(200)

        self.set_default_size(400, 500)
        self.set_title("Yavix Center")
        self.set_child(self.stack)

        self.main_page = MainPage() 
        self.updater_page = UpdaterPage()
        self.cleaner_page = CleanerPage()
        self.driver_page = DriverPage()
        self.productivity_page = ProductivityPage()
        self.theme_page = ThemePage()

        self.stack.add_named(self.updater_page, "updater_page")      
        self.stack.add_named(self.cleaner_page, "cleaner_page")  
        self.stack.add_named(self.driver_page, "driver_page")
        self.stack.add_named(self.productivity_page, "productivity_page")
        self.stack.add_named(self.theme_page, "theme_page")
        self.stack.add_named(self.main_page, "main_page")

        self.main_page.updater_button.connect("clicked", self.show_updater_page)
        self.updater_page.back_btn.connect("clicked", self.show_main_page)

        self.main_page.cleaner_button.connect("clicked", self.show_cleaner_page)
        self.cleaner_page.back_btn.connect("clicked", self.show_main_page)

        self.main_page.driver_button.connect("clicked", self.show_driver_page)
        self.driver_page.back_btn.connect("clicked", self.show_main_page)
    
        self.main_page.productivity_button.connect("clicked", self.show_productivity_page)
        self.productivity_page.back_btn.connect("clicked", self.show_main_page)

        self.main_page.theme_button.connect("clicked", self.show_theme_page)
        self.theme_page.back_btn.connect("clicked", self.show_main_page)

        self.stack.set_visible_child_name("main_page")
        
    def show_main_page(self, button):
        self.stack.set_visible_child_name("main_page")
    
    def show_updater_page(self, button):
        self.stack.set_visible_child_name("updater_page")
        
    def show_cleaner_page(self, button):
        self.stack.set_visible_child_name("cleaner_page")
        
    def show_driver_page(self, button):
        self.stack.set_visible_child_name("driver_page")
        
    def show_productivity_page(self, button):
        self.stack.set_visible_child_name("productivity_page")

    def show_theme_page(self, button):
        self.stack.set_visible_child_name("theme_page")


class CenterApp(Adw.Application):
    def __init__(self):
        super().__init__(application_id="com.luigiano-code.Yavix-center")

    def do_activate(self):
        win = MainWindow(self)
        win.present()

if __name__ == "__main__":
    app = CenterApp()
    app.run(sys.argv)
