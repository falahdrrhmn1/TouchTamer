#ifndef NUMPANEL_H
#define NUMPANEL_H

#include <X11/Xlib.h>
#include <stdbool.h>

/* Small number-key panel drawn with Xlib + cairo (no GTK): created once at
 * startup and kept unmapped, so showing it is instant. Transparent, blurred by
 * Compiz, click-through, bottom centre just above the dock. */
typedef struct NumPanel NumPanel;

NumPanel *numpanel_new(Display *dpy, const char *const labels[12]);
void numpanel_show(NumPanel *p, bool locked);
void numpanel_hit(NumPanel *p, int cell);        /* flash one key */
void numpanel_hide(NumPanel *p);
/* Expose events for the panel window; returns true when handled. */
bool numpanel_xevent(NumPanel *p, XEvent *ev);
void numpanel_free(NumPanel *p);

#endif
