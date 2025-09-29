#include <gst/gst.h>
#include <glib.h>
#include <stdbool.h>

/* Callback for linking decodebin's dynamic pads to the next element.
 * decodebin creates pads at runtime depending on the stream type.
 * This ensures that the decoded video gets linked to the converter.
 */
static void
on_pad_added (GstElement *element, GstPad *pad, gpointer data)
{
    GstPad *sinkpad;
    GstElement *next = (GstElement *) data;

    /* Get the sink pad of the next element (videoconvert) */
    sinkpad = gst_element_get_static_pad (next, "sink");

    /* Link the newly created decodebin pad to the converter's sink pad */
    gst_pad_link (pad, sinkpad);

    gst_object_unref (sinkpad);
}

int main (int argc, char *argv[])
{
    GstElement *pipeline, *source, *decoder, *conv, *capsfilter, *drawshape, *sink;
    GstBus *bus;
    GstMessage *msg;
    gchar *temp, mode[20], value[20];
    gint k = 0, j;

    /* Initialize GStreamer */
    gst_init (&argc, &argv);

    /* Create pipeline and elements */
    pipeline   = gst_pipeline_new ("draw-shape");
    source     = gst_element_factory_make ("filesrc", "file-source");
    decoder    = gst_element_factory_make ("decodebin", "decoder");
    conv       = gst_element_factory_make ("videoconvert", "converter");
    capsfilter = gst_element_factory_make ("capsfilter", "capsfilter");
    drawshape  = gst_element_factory_make ("drawshape", "draw-shape");
    sink       = gst_element_factory_make ("autovideosink", "output");

    if (!pipeline || !source || !decoder || !conv || !capsfilter || !drawshape || !sink) {
        g_printerr ("One element could not be created. Exiting.\n");
        return -1;
    }

    /* Configure drawshape properties from CLI arguments */
    for (int i = 2; i < argc; i++) {
        temp = argv[i];
        for (j = 0; temp[j] != '='; j++)
            mode[k++] = temp[j];
        k = 0;
        for (j++; temp[j] != '\0'; j++)
            value[k++] = temp[j];

        if (g_ascii_strcasecmp(mode, "shape-color") == 0) {
            g_object_set (G_OBJECT (drawshape), "shape-color", value, NULL);
        } else if (g_ascii_strcasecmp(mode, "draw-coordinates") == 0) {
            g_object_set (G_OBJECT (drawshape), "draw-coordinates", value, NULL);
        } else if (g_ascii_strcasecmp(mode, "fill-mode") == 0) {
            g_object_set (G_OBJECT (drawshape), "fill-mode", value, NULL);
        } else if (g_ascii_strcasecmp(mode, "copy-coordinates") == 0) {
            g_object_set (G_OBJECT (drawshape), "copy-coordinates", value, NULL);
        } else if (g_ascii_strcasecmp(mode, "shape") == 0) {
            g_object_set (G_OBJECT (drawshape), "shape", value, NULL);
        } else if (g_ascii_strcasecmp(mode, "shape-size") == 0) {
            gint size = 0;
            for (gint i = 0; i < k ; i++) {
                size = (size * 10) + (value[i] - '0');
            }
            g_object_set (G_OBJECT (drawshape), "shape-size", size, NULL);
        } else if (g_ascii_strcasecmp(mode, "alpha") == 0) {
            gint size = 0;
            for (gint i = 0; i < k ; i++) {
                size = (size * 10) + (value[i] - '0');
            }
            g_object_set (G_OBJECT (drawshape), "alpha", size, NULL);
        } else if (g_ascii_strcasecmp(mode, "strict-mode") == 0) {
            if (g_ascii_strcasecmp(value, "true") == 0)
                g_object_set (G_OBJECT (drawshape), "strict-mode", true, NULL);
            else
                g_object_set (G_OBJECT (drawshape), "strict-mode", false, NULL);
        } else {
            g_error("\nInvalid argument. Supported options:\n"
                    "  shape-color=<value>\n"
                    "  draw-coordinates=<value>\n"
                    "  fill-mode=<value>\n"
                    "  copy-coordinates=<value>\n"
                    "  shape=<value>\n"
                    "  shape-size=<number>\n"
                    "  alpha=<number>\n"
                    "  strict-mode=<true|false>\n");
        }

        k = 0;
        memset(mode, '\0', sizeof(mode));
        memset(value, '\0', sizeof(value));
    }

    /* Set the input filename */
    g_object_set (G_OBJECT (source), "location", argv[1], NULL);

    /* Ensure that drawshape always gets NV12 format (required by its pad templates) */
    GstCaps *caps = gst_caps_from_string ("video/x-raw,format=NV12");
    g_object_set (G_OBJECT (capsfilter), "caps", caps, NULL);
    gst_caps_unref (caps);

    /* Build the pipeline */
    gst_bin_add_many (GST_BIN (pipeline),
                      source, decoder, conv, capsfilter, drawshape, sink, NULL);

    /* Link static parts of the pipeline */
    gst_element_link (source, decoder);
    gst_element_link_many (conv, capsfilter, drawshape, sink, NULL);

    /* Link decoder dynamically (pad-added signal) */
    g_signal_connect (decoder, "pad-added", G_CALLBACK (on_pad_added), conv);

    /* Start playing */
    gst_element_set_state (pipeline, GST_STATE_PLAYING);

    /* Wait until EOS (End of Stream) */
    bus = gst_element_get_bus (pipeline);
    msg = gst_bus_timed_pop_filtered (bus, GST_CLOCK_TIME_NONE, GST_MESSAGE_EOS);

    if (GST_MESSAGE_TYPE(msg) == GST_MESSAGE_EOS)
        g_print ("End-Of-Stream reached.\n");

    /* Clean up */
    gst_element_set_state (pipeline, GST_STATE_NULL);
    gst_object_unref (GST_OBJECT (pipeline));
    gst_object_unref (bus);
    gst_message_unref (msg);

    return 0;
}
