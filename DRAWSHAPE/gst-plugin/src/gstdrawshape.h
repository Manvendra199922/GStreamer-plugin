#ifndef __GST_DRAWSHAPE_H__
#define __GST_DRAWSHAPE_H__

#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif
#include <glib.h>
#include <gst/gst.h>
#include <math.h>
G_BEGIN_DECLS

#define GST_TYPE_DRAWSHAPE (gst_draw_shape_get_type())


typedef struct _GstDrawShape
{
  GstElement element;

  GstPad *sinkpad, *srcpad;

  gint shape_size;
  gint alpha;
  gboolean strict_mode;
  gchar *draw_coordinates;
  gchar *shape;
  gchar *shape_color;
  gchar *fill_mode;
  gchar *copy_coordinates;
}GstDrawShape;

enum
{
        PROP_0,
        PROP_DRAW_COORDINATES,
        PROP_SHAPE,
        PROP_SHAPE_SIZE,
        PROP_SHAPE_COLOR,
        PROP_FILL_MODE,
        PROP_COPY_COORDINATES,
        PROP_ALPHA,
        PROP_STRICT_MODE
};

typedef struct _GstDrawShapeClass {
  GstElementClass parent_class;
}GstDrawShapeClass;

G_DEFINE_TYPE (GstDrawShape, gst_draw_shape, GST_TYPE_ELEMENT);

GST_ELEMENT_REGISTER_DEFINE (draw_shape, "draw_shape", GST_RANK_NONE,
                GST_TYPE_DRAWSHAPE);

static void gst_draw_shape_set_property (GObject * object,
                guint prop_id, const GValue * value, GParamSpec * pspec);
static void gst_draw_shape_get_property (GObject * object,
                guint prop_id, GValue * value, GParamSpec * pspec);

static GstFlowReturn gst_draw_shape_chain (GstPad * pad,
                GstObject * parent, GstBuffer * buf);

void coordinates (GstDrawShape *filter, gint frame_height , gint frame_width, GstMapInfo info);
void get_nv12_color_values(const gchar *color_name, gint *y, gint *u, gint *v);
int draw_square(GstMapInfo info, gint frame_width, gint frame_height, GstDrawShape *filter, gint x_axis, gint y_axis);
int draw_rectangle(GstMapInfo info, gint frame_width, gint frame_height, GstDrawShape *filter, gint x_axis, gint y_axis);
int draw_circle(GstMapInfo info, gint frame_width, gint frame_height, GstDrawShape *filter, gint x_axis, gint y_axis);
int draw_triangle(GstMapInfo info, gint frame_width, gint frame_height, GstDrawShape *filter, gint x_axis, gint y_axis);

#define GST_DRAWSHAPE(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj),GST_TYPE_DRAWSHAPE,GstDrawShape))
#define GST_DRAWSHAPE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST((klass),GST_TYPE_DRAWSHAPE,GstDrawShapeClass))
#define GST_IS_DRAWSHAPE(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj),GST_TYPE_DRAWSHAPE))
#define GST_IS_DRAWSHAPE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE((klass),GST_TYPE_DRAWSHAPE))


G_END_DECLS

GType gst_draw_shape_get_type (void);

GST_ELEMENT_REGISTER_DECLARE(draw_shape)
#endif /* __GST_DRAWSHAPE_H__ */

