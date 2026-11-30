/* GTK3 on-screen percentage panel, created lazily on first use. */
#include "hud.h"

#include <gtk/gtk.h>
#include <stdlib.h>

struct Hud {
    const Config *cfg;
    bool inited;
    GtkWidget *window;
    GtkWidget *label;
    GtkWidget *bar;
    guint timeout;
};

static gboolean hide_cb(gpointer data)
{
    Hud *hud = data;
    if (hud->window)
        gtk_widget_hide(hud->window);
    hud->timeout = 0;
    return G_SOURCE_REMOVE;
}

static void monitor_geometry(int *x, int *y, int *w, int *h)
{
    *x = 0;
    *y = 0;
    *w = 1920;
    *h = 1080;

    GdkDisplay *display = gdk_display_get_default();
    if (!display)
        return;
    GdkMonitor *mon = gdk_display_get_primary_monitor(display);
    if (!mon)
        mon = gdk_display_get_monitor(display, 0);
    if (!mon)
        return;
    GdkRectangle geo;
    gdk_monitor_get_geometry(mon, &geo);
    *x = geo.x;
    *y = geo.y;
    *w = geo.width;
    *h = geo.height;
}

static bool build(Hud *hud)
{
    if (hud->inited)
        return hud->window != NULL;
    hud->inited = true;

    if (!gtk_init_check(NULL, NULL))
        return false;

    const Config *cfg = hud->cfg;

    GtkWidget *win = gtk_window_new(GTK_WINDOW_POPUP);
    gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(win), FALSE);
    gtk_window_set_skip_taskbar_hint(GTK_WINDOW(win), TRUE);
    gtk_window_set_skip_pager_hint(GTK_WINDOW(win), TRUE);
    gtk_window_set_accept_focus(GTK_WINDOW(win), FALSE);
    gtk_window_set_focus_on_map(GTK_WINDOW(win), FALSE);
    gtk_window_set_keep_above(GTK_WINDOW(win), TRUE);
    gtk_window_set_type_hint(GTK_WINDOW(win), GDK_WINDOW_TYPE_HINT_NOTIFICATION);
    gtk_widget_set_opacity(win, cfg->alpha / 255.0);

    GdkScreen *screen = gtk_widget_get_screen(win);
    GdkVisual *visual = gdk_screen_get_rgba_visual(screen);
    if (visual) {
        gtk_widget_set_visual(win, visual);
        gtk_widget_set_app_paintable(win, TRUE);
    }

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_set_name(box, "ttbox");
    gtk_container_set_border_width(GTK_CONTAINER(box), 16);
    GtkWidget *label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    GtkWidget *bar = gtk_progress_bar_new();
    gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), bar, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(win), box);

    static const char css[] =
        "window { background: transparent; }"
        "#ttbox { background-color: rgba(18,18,18,0.94); border-radius: 12px; }"
        "#ttbox label { color: #ffffff; font-size: 15px; font-weight: bold; }"
        "#ttbox progressbar trough { min-height: 8px; border-radius: 4px; "
        "background-color: rgba(255,255,255,0.18); }"
        "#ttbox progressbar progress { min-height: 8px; border-radius: 4px; "
        "background-color: #4ea1ff; }";
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css, -1, NULL);
    if (screen)
        gtk_style_context_add_provider_for_screen(
            screen, GTK_STYLE_PROVIDER(provider),
            GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);

    hud->window = win;
    hud->label = label;
    hud->bar = bar;
    return true;
}

Hud *hud_new(const Config *cfg)
{
    Hud *hud = calloc(1, sizeof(*hud));
    if (!hud)
        return NULL;
    hud->cfg = cfg;
    hud->inited = false;
    hud->timeout = 0;
    return hud;
}

void hud_show(Hud *hud, const char *title, int pct)
{
    if (!hud)
        return;
    if (!build(hud) || !hud->window)
        return;

    char text[128];
    snprintf(text, sizeof(text), "%s   %d%%", title, pct);
    gtk_label_set_text(GTK_LABEL(hud->label), text);

    double frac = pct / 100.0;
    if (frac < 0.0)
        frac = 0.0;
    if (frac > 1.0)
        frac = 1.0;
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(hud->bar), frac);

    const int width = 320;
    const int height = 86;
    int mx, my, mw, mh;
    monitor_geometry(&mx, &my, &mw, &mh);
    int x = mx + (mw - width) / 2;
    int y = my + mh - height - 120;

    gtk_window_resize(GTK_WINDOW(hud->window), width, height);
    gtk_window_move(GTK_WINDOW(hud->window), x, y);
    gtk_widget_show_all(hud->window);
    GdkWindow *gw = gtk_widget_get_window(hud->window);
    if (gw)
        gdk_window_raise(gw);

    if (hud->timeout)
        g_source_remove(hud->timeout);
    hud->timeout = g_timeout_add((guint)hud->cfg->hide_after_ms, hide_cb, hud);
}

void hud_free(Hud *hud)
{
    if (!hud)
        return;
    if (hud->timeout)
        g_source_remove(hud->timeout);
    if (hud->window)
        gtk_widget_destroy(hud->window);
    free(hud);
}
