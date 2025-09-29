/*
 * GStreamer
 * Copyright (C) 2005 Thomas Vander Stichele <thomas@apestaart.org>
 * Copyright (C) 2005 Ronald S. Bultje <rbultje@ronald.bitfreak.net>
 * Copyright (C) 2025  <<user@hostname.org>>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 *
 * Alternatively, the contents of this file may be used under the
 * GNU Lesser General Public License Version 2.1 (the "LGPL"), in
 * which case the following provisions apply instead of the ones
 * mentioned above:
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 59 Temple Place - Suite 330,
 * Boston, MA 02111-1307, USA.
 */


#include "gstdrawshape.h"

GST_DEBUG_CATEGORY_STATIC (gst_draw_shape_debug);
#define GST_CAT_DEFAULT gst_draw_shape_debug


/*
 * This function is for capabilities of the inputs and outputs.
 * 1. GstStaticPadTemplate -> is a template that describes the properties and
 *    capabilities of a pad (a connection point in a pipeline) that can be used
 *   to create a static pad.
 *
 * 2. sink_factory -> a mechanism for creating instances of sink elements
 *    (which consume data).
 *
 * 3. GST_STATIC_PAD_TEMPLATE ->
 * 	@padname: the name template of the pad
 *	@dir: the GstPadDirection of the pad (GST_PAD_SINK)
 *		 @GST_PAD_UNKNOWN: direction is unknown.
 *		 @GST_PAD_SRC: the pad is a source pad.
 *		 @GST_PAD_SINK: the pad is a sink pad.
 * 	@pres: the GstPadPresence of the pad (GST_PAD_ALWAYS)
 * 		 @GST_PAD_ALWAYS: the pad is always available
 *		 @GST_PAD_SOMETIMES: the pad will become available depending
 *		                     on the media stream.
 *		 @GST_PAD_REQUEST: the pad is only available on request with.
 * 	@caps: the GstStaticCaps of the pad (GST_STATIC_CAPS)
 * 		 @GST_STATIC_CAPS: with this you can add your own caps.
 */
static GstStaticPadTemplate sink_factory = GST_STATIC_PAD_TEMPLATE ("sink",
		GST_PAD_SINK,
		GST_PAD_ALWAYS,
		GST_STATIC_CAPS (
			"video/x-raw, " "format = (string) NV12, "
			"width = [480, 1960], "
			"height = [240, 1080], "
			"framerate = [15/1, 60/1], " )
		);

static GstStaticPadTemplate src_factory = GST_STATIC_PAD_TEMPLATE ("src",
		GST_PAD_SRC,
		GST_PAD_ALWAYS,
		GST_STATIC_CAPS (
			"video/x-raw, " "format = (string) NV12, ")
		);

#define gst_draw_shape_parent_class parent_class
/* GObject vmethod implementations */

/* initialize the drawshape's class */
/*
 * This function initializes the class for the GstDrawShape element.
 * It sets properties and metadata for the element and adds pad templates.
 *
 * 1. GObjectClass and GstElementClass casting:
 *    - Arguments:
 *      	@klass: The class structure of the element
 *      		(cast to `GObjectClass` and `GstElementClass`).
 *    - This function casts the `klass` argument to the appropriate types
 *    	(`GObjectClass` and `GstElementClass`)
 *      to access GObject and GstElement class methods for the element.
 *
 * 2. g_object_class_install_property:
 *    - Arguments:
 *      	@gobject_class: The GObject class structure where the property
 *      		        is to be installed.
 *      	@property_id: The property identifier
 *      		      (for example `PROP_SHAPE`).
 *      	@pspec: A pointer to a `GParamSpec` structure that describes
 *      		the property.
 *    - This function installs properties (e.g., `shape`, `shape-size`,
 *      `shape-color`, etc.) in the GObject class, making them accessible to
 *      the GObject system and allowing them to be set and retrieved
 *      dynamically.
 *    - For g_param_spec_string, the arguments are as follows:
 *      	- @name: The name of the property (e.g., `"shape"`,
 *      	         `"shape-color"`).
 *      	- @nick: A short, human-readable name (e.g., `"Shape"`,
 *      	         `"Shape Color"`).
 *      	- @blurb: A detailed description explaining the property (e.g.,
 *      	          `"Shape to draw (square, rectangle, circle,
 *      	          triangle)"`).
 *      	- @default_value: The default value for the property (e.g.,
 *      	  `"square"`, `"red"`, etc.).
 *      	- @flags: The property flags (e.g., `G_PARAM_READWRITE`).
 * 3. gst_element_class_set_static_metadata:
 *    - Arguments:
 *      	@gstelement_class: The GstElement class structure where
 *      			   metadata is to be set.
 *      	@long_name: A string that describes the long name of the
 *      		    element (e.g., "Draw Shape").
 *      	@category: A string that describes the category of the element
 *      		   (e.g., "Generic").
 *      	@description: A string that describes the functionality of the
 *      		      element.
 *      	@author: A string that specifies the author of the element.
 *    - This function sets the static metadata for the element, which is useful
 *      for GStreamer’s introspection and provides information about the
 *      element.
 *
 * 4. gst_element_class_add_pad_template:
 *    - Arguments:
 *      	@gstelement_class: The GstElement class to which the pad
 *      		           template will be added.
 *      	@pad_template: A pointer to a `GstPadTemplate` object
 *      		       (like `src_factory` or `sink_factory`).
 *    - This function adds pad templates (source and sink pads) to the element
 *    	class, making the pads part of the
 *      element’s capabilities and allowing them to be connected in a GStreamer
 *      pipeline.
 */
	static void
gst_draw_shape_class_init (GstDrawShapeClass * klass)
{
	GObjectClass *gobject_class;
	GstElementClass *gstelement_class;

	gobject_class = (GObjectClass *) klass;
	gstelement_class = (GstElementClass *) klass;

	gobject_class->set_property = gst_draw_shape_set_property;
	gobject_class->get_property = gst_draw_shape_get_property;

	g_object_class_install_property (gobject_class, PROP_SHAPE,
			g_param_spec_string ("shape", "Shape",
				"Shape to draw (square, rectangle, circle,"
				"triangle)", "square", G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_SHAPE_SIZE,
			g_param_spec_int ("shape-size", "Shape Size",
				"Size of the shape in pixels", 1, G_MAXINT, 50,
				G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_SHAPE_COLOR,
			g_param_spec_string ("shape-color", "Shape Color",
				"Color of the shape (red, green, blue)",
				"red", G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_FILL_MODE,
			g_param_spec_string ("fill-mode", "Fill Mode",
				"Fill mode: no-fill, color, copy",
				"no-fill", G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_DRAW_COORDINATES,
			g_param_spec_string ("draw-coordinates",
				"Draw Coordinates", "Center coordinates to"
				"draw the shape, format: <x,y>",
				NULL, G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_COPY_COORDINATES,
			g_param_spec_string ("copy-coordinates",
				"Copy Coordinates", "Source coordinates for"
				"fill-mode=copy, format: <x,y>",
				NULL, G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_ALPHA,
			g_param_spec_int ("alpha", "Alpha",
				"Alpha blending value (0-100), -1 for"
				"disabled",
				-1, 100, -1, G_PARAM_WRITABLE));

	g_object_class_install_property (gobject_class, PROP_STRICT_MODE,
			g_param_spec_boolean ("strict-mode", "Strict Mode",
				"Enable strict mode (warnings as errors)",
				FALSE, G_PARAM_WRITABLE));

	gst_element_class_set_static_metadata (gstelement_class,
			"Draw Shape",
			"Generic",
			"To draw shapes on the running video stream according"
			"to the input",
			"Manvendra Pratap Singh <manvendra.singh@moschip.com>");

	gst_element_class_add_pad_template (gstelement_class,
			gst_static_pad_template_get (&src_factory));
	gst_element_class_add_pad_template (gstelement_class,
			gst_static_pad_template_get (&sink_factory));
}
/*
 * This function initializes the pads (sink and source) for the GstDrawShape
 * filter element. It uses static pad templates to create pads and sets
 * necessary properties for chain functions.
 *
 * 1. gst_pad_new_from_static_template:
 *    - Arguments:
 *      	@template: A pointer to the GstStaticPadTemplate that defines
 *      		   the pad's properties.
 *      	@name: A string representing the name of the pad being created.
 *    - Creates a new GstPad based on a predefined static template (either
 *      `sink_factory` or `src_factory`).
 *
 * 2. gst_pad_set_chain_function:
 *    - Arguments:
 *      	@pad: The pad on which the chain function is to be set.
 *      	@chain_function: A function pointer to the chain function that
 *      			 will process data for the pad.
 *    - Sets the function that processes data on the pad. The
 *    	`gst_draw_shape_chain` function is set as the chain function for the
 *    	 sink pad.
 *
 * 3. GST_PAD_SET_PROXY_CAPS:
 *    - Arguments:
 *      	@pad: The pad on which proxy capabilities are to be set.
 *    - This macro sets the pad to use proxy capabilities, meaning the pad will
 *      inherit capabilities from the connected pad.
 *
 * 4. gst_element_add_pad:
 *    - Arguments:
 *      	@element: The element to which the pad will be added.
 *      	@pad: The pad that will be added to the element.
 *    - Adds the pad to the GstElement so that it becomes part of the element's
 *      internal structure.
 */
	static void
gst_draw_shape_init (GstDrawShape * filter)
{
	filter->sinkpad = gst_pad_new_from_static_template (&sink_factory,
			"sink");
	gst_pad_set_chain_function (filter->sinkpad,
			GST_DEBUG_FUNCPTR (gst_draw_shape_chain));
	GST_PAD_SET_PROXY_CAPS (filter->sinkpad);
	gst_element_add_pad (GST_ELEMENT (filter), filter->sinkpad);

	filter->srcpad = gst_pad_new_from_static_template (&src_factory,
			"src");
	GST_PAD_SET_PROXY_CAPS (filter->srcpad);
	gst_element_add_pad (GST_ELEMENT (filter), filter->srcpad);

}

/*
 * This function sets the value of object properties when they are modified
 * using g_object_set(). Each property is identified by an enum
 * (e.g., PROP_SHAPE) and set to the appropriate field in the GstDrawShape
 * struct.
 *
 * Function signature:
 *   void gst_draw_shape_set_property (
 *       GObject     *object,     // The instance whose property is being set
 *       guint        prop_id,    // The ID of the property
 *       const GValue *value,     // The new value being assigned
 *       GParamSpec  *pspec       // Metadata describing the property
 *   );
 *
 * 1. g_value_dup_string:
 *    - Arguments:
 *      	@value: A pointer to a GValue holding the string value.
 *    - Returns a newly allocated copy of the string stored in the GValue.
 *    - Used for properties with string types (e.g., shape, fill-mode,
 *      coordinates).
 *
 * 2. g_value_get_int:
 *    - Arguments:
 *     		@value: A pointer to a GValue holding the integer value.
 *    - Returns the integer stored in the GValue.
 *    - Used for integer properties (e.g., shape-size, alpha).
 *
 * 3. g_value_get_boolean:
 *    - Arguments:
 *      	@value: A pointer to a GValue holding the boolean value.
 *    - Returns the boolean value stored in the GValue.
 *    - Used for boolean properties (e.g., strict-mode).
 *
 * 4. G_OBJECT_WARN_INVALID_PROPERTY_ID:
 *    - Arguments:
 *      	@object: The object on which the warning occurred.
 *      	@prop_id: The ID of the invalid property.
 *      	@pspec: Metadata of the property (used in the warning message).
 *    - Emits a warning if an unknown property ID is encountered during
 *      set_property().
 */
	static void
gst_draw_shape_set_property (GObject * object, guint prop_id,
		const GValue * value, GParamSpec * pspec)
{
	GstDrawShape *filter = GST_DRAWSHAPE (object);

	switch (prop_id) {
		case PROP_DRAW_COORDINATES:
		 filter->draw_coordinates = g_value_dup_string (value);
		  break;

		case PROP_SHAPE:
		  filter->shape = g_value_dup_string (value);
		  break;

		case PROP_SHAPE_SIZE:
		  filter->shape_size = g_value_get_int (value);
		  break;

		case PROP_SHAPE_COLOR:
		  filter->shape_color = g_value_dup_string (value);
		  break;

		case PROP_FILL_MODE:
		  filter->fill_mode = g_value_dup_string (value);
		  break;

		case PROP_COPY_COORDINATES:
		  filter->copy_coordinates = g_value_dup_string (value);
		  break;

		case PROP_ALPHA:
		  filter->alpha = g_value_get_int (value);
		  break;

		case PROP_STRICT_MODE:
		  filter->strict_mode = g_value_get_boolean (value);
		  break;

		default:
			G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id,
					pspec);
			break;
	}
}

/*
 * This function retrieves the value of an object's property when
 * g_object_get() is called. It uses the property ID to determine which
 * property to return and assigns the value to the GValue.
 *
 * Function signature:
 *   void gst_draw_shape_get_property (
 *       GObject    *object,     // The instance whose property is being
 *       			 //retrieved
 *       guint       prop_id,    // The ID of the property
 *       GValue     *value,      // The location to store the returned property
 *       			 //value
 *       GParamSpec *pspec       // Metadata describing the property
 *   );
 *
 *   1. g_value_set_string:
 *    - Arguments:
 *      	@value: A pointer to a GValue to store the string.
 *      	@string: The string value to set.
 *    - Sets a string value inside the GValue. Used for string properties like
 *      shape, fill-mode, coordinates, etc.
 *
 * 2. g_value_set_int:
 *    - Arguments:
 *      	@value: A pointer to a GValue to store the integer.
 *      	@int: The integer value to set.
 *    - Sets an integer value in the GValue. Used for integer properties such
 *    	as shape-size and alpha.
 *
 * 3. g_value_set_boolean:
 *    - Arguments:
 *      	@value: A pointer to a GValue to store the boolean.
 *      	@boolean: The boolean value to set.
 *    - Sets a boolean value in the GValue. Used for boolean properties like
 *    	strict-mode.
 *
 * 4. G_OBJECT_WARN_INVALID_PROPERTY_ID:
 *    - Arguments:
 *      	@object: The object on which the invalid property access
 *      		 occurred.
 *      	@prop_id: The unknown property ID.
 *     		@pspec: Metadata of the property (used in the warning).
 *    - Emits a warning if an unrecognized property ID is used during
 *    	get_property().
 */
	static void
gst_draw_shape_get_property (GObject * object, guint prop_id,
		GValue * value, GParamSpec * pspec)
{
	GstDrawShape *filter = GST_DRAWSHAPE (object);

	switch (prop_id) {
		case PROP_DRAW_COORDINATES:
			g_value_set_string (value, filter->draw_coordinates);
			break;

		case PROP_SHAPE:
			g_value_set_string (value, filter->shape);
			break;

		case PROP_SHAPE_SIZE:
			g_value_set_int (value, filter->shape_size);
			break;

		case PROP_SHAPE_COLOR:
			g_value_set_string (value, filter->shape_color);
			break;

		case PROP_FILL_MODE:
			g_value_set_string (value, filter->fill_mode);
			break;

		case PROP_COPY_COORDINATES:
			g_value_set_string (value, filter->copy_coordinates);
			break;

		case PROP_ALPHA:
			g_value_set_int (value, filter->alpha);
			break;

		case PROP_STRICT_MODE:
			g_value_set_boolean (value, filter->strict_mode);
			break;

		default:
			G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id,
					pspec);
			break;
	}
}

/*
 * This function implements the chain function for the sink pad. It is called
 * whenever a buffer is pushed to this pad. The function processes the buffer
 * and pushes it to the source pad after optionally modifying it.
 *
 * Function signature:
 *   GstFlowReturn gst_draw_shape_chain (
 *       GstPad    *pad,     // The pad receiving the buffer (sink pad)
 *       GstObject *parent,  // The parent element (cast to GstDrawShape)
 *       GstBuffer *buf      // The buffer to process
 *   );
 *
 * 1. GST_DRAWSHAPE:
 *    - Macro to cast the parent object (of type GstObject) to GstDrawShape.
 *    - Used to access the element's properties (like shape, color,
 *    	coordinates).
 *
 * 2. gst_pad_get_current_caps:
 *    - Arguments:
 *      	@pad: The pad from which to retrieve the current negotiated
 *      	      caps.
 *    - Returns the current `GstCaps` (capabilities) set on the pad.
 *    - Used to extract properties such as width and height from the video
 *    	stream.
 *
 * 3. gst_caps_get_structure:
 *    - Arguments:
 *      	@caps: A pointer to a GstCaps.
 *      	@index: Index of the structure (0 in this case, since usually
 *      		there's only one).
 *    - Retrieves the `GstStructure` from the `GstCaps` which contains
 *    	key-value pairs like width, height, etc.
 *
 * 4. gst_buffer_map:
 *    - Arguments:
 *      	@buffer: The GstBuffer to map.
 *      	@info: Pointer to GstMapInfo where the mapped memory details
 *      	       will be stored.
 *      	@flags: Access flags (e.g., GST_MAP_WRITE to write to the
 *      		buffer).
 *    - Maps the buffer's memory so it can be accessed (written to, in this
 *    	case).
 *    - Returns TRUE on success, FALSE on failure.
 *
 * 5. gst_structure_get_int:
 *    - Arguments:
 *      	@structure: The GstStructure containing the fields.
 *      	@field_name: The name of the field to retrieve (e.g., "width",
 *      		     "height").
 *      	@value: Output pointer to store the integer value.
 *    - Extracts an integer value from a GstStructure field.
 *    - Returns TRUE on success, FALSE if the field is missing or wrong type.
 *
 * 6. coordinates (custom function):
 *    - Arguments:
 *      	@filter: GstDrawShape object containing coordinates/settings.
 *      	@frame_height: Height of the video frame.
 *      	@frame_width: Width of the video frame.
 *      	@info: Mapped buffer info with raw frame data.
 *    - A user-defined function that validates and processes drawing
 *    	coordinates.
 *
 * 7. gst_buffer_unmap:
 *    - Arguments:
 *      	@buffer: The GstBuffer whose memory was mapped.
 *      	@info: GstMapInfo used for the mapping.
 *    - Unmaps a previously mapped buffer.
 *    - Must be called after done accessing the memory.
 *
 * 8. gst_caps_unref:
 *    - Arguments:
 *      	@caps: The GstCaps to unreference.
 *    - Decreases the reference count of the GstCaps, freeing if no more
 *    	references.
 *
 * 9. gst_pad_push:
 *    - Arguments:
 *      	@pad: The source pad to push the buffer to.
 *      	@buffer: The buffer to be pushed downstream.
 *    - Pushes the processed buffer to the next element in the pipeline.
 *    - Returns a GstFlowReturn indicating success or type of flow error.
 */
	static GstFlowReturn
gst_draw_shape_chain(GstPad *pad, GstObject *parent, GstBuffer *buf)
{
	GstDrawShape *filter = GST_DRAWSHAPE(parent);
	GstMapInfo info;
	GstCaps *caps = gst_pad_get_current_caps(pad);
	GstStructure *structure = gst_caps_get_structure(caps, 0);
	if (!gst_buffer_map(buf, &info, GST_MAP_WRITE)) {
		GST_ERROR_OBJECT(filter, "Failed to map buffer");
		return GST_FLOW_ERROR;
	}

	// Get the width and height from the filter's caps or hardcode them
	gint frame_width, frame_height;
	if (!gst_structure_get_int(structure, "width", &frame_width) ||
        !gst_structure_get_int(structure, "height", &frame_height)) {
		GST_ERROR_OBJECT(filter, "Failed to get width/height from"
				" caps");
		gst_buffer_unmap(buf, &info);
		gst_caps_unref(caps);
        	return GST_FLOW_ERROR;
    	}
	coordinates (filter, frame_height , frame_width, info);
	gst_buffer_unmap(buf, &info);
	return gst_pad_push(filter->srcpad, buf);
}

/*
 * This function parses the center coordinates from the string in the filter
 * (if provided), validates their position within the frame bounds, and invokes
 * the appropriate shape-drawing function.
 *
 * Function signature:
 *   void coordinates (
 *       GstDrawShape *filter,       // The plugin instance with drawing
 *       			     //properties
 *       gint frame_height,          // Height of the video frame
 *       gint frame_width,           // Width of the video frame
 *       GstMapInfo info             // Mapped memory of the video buffer
 *   );
 *
 * 1. g_strdup:
 *    - Arguments:
 *      	@str: The input string to duplicate.
 *    - Returns a newly allocated copy of the string.
 *    - Used here to copy `draw_coordinates` string safely before parsing it.
 *
 * 2. g_ascii_strcasecmp:
 *    - Arguments:
 *      	@s1, @s2: Two strings to compare case-insensitively.
 *    - Returns 0 if the strings are equal (ignoring case).
 *    - Used to match shape names like "square", "rectangle", etc.
 *
 * 3. g_warning / g_error:
 *    - Arguments:
 *      	@format: A format string (like printf).
 *    - Logs a warning or error. `g_error()` aborts the program;
 *    	`g_warning()` logs and continues.
 *    - Used for strict mode behavior on invalid or out-of-bounds coordinates.
 *
 * 4. draw_square / draw_rectangle / draw_circle / draw_triangle
 * 	(custom functions):
 *    - Arguments:
 *      	@info: Mapped buffer data (pixel array).
 *      	@frame_width, @frame_height: Dimensions of the video frame.
 *      	@filter: Plugin object containing settings like color, size.
 *      	@x_axis, @y_axis: Coordinates where the shape should be drawn.
 *    - These are user-defined shape-rendering functions that modify the buffer.
 *
 * Behavior Notes:
 * - Coordinates are expected in the format "<x,y>" (e.g., "<120,300>").
 * - If `draw_coordinates` is NULL, defaults to the center of the frame.
 * - If coordinates are on the edge of the frame, it's considered out-of-bounds.
 * - If no valid shape is specified, it defaults to drawing a square.
 */
	void
coordinates (GstDrawShape *filter, gint frame_height , gint frame_width,
		GstMapInfo info){

	gint x_axis = 0, y_axis = 0, i1;
	if (filter -> draw_coordinates) {
		gchar *coordinates = g_strdup(filter -> draw_coordinates);
		for (i1 = 1; *(coordinates + i1) != ','; i1++) {
			x_axis = (x_axis * 10) + (*(coordinates + i1) - '0');
		}
		for (; *(coordinates + i1) != '>'; i1++) {
			if (*(coordinates + i1) == ',')
				continue;
			y_axis = (y_axis * 10) + (*(coordinates + i1) - '0');
		}
	} else {
		x_axis = frame_width / 2;
		y_axis = frame_height / 2;
	}
	if (x_axis == 0 || x_axis == frame_width || y_axis == 0
			|| y_axis == frame_height) {
		if (!filter->strict_mode)
			g_warning("Out of range coordinates found");
		else
			g_error("Out of range coordinates found\n");
	}
	if (!(filter -> shape) || (g_ascii_strcasecmp((filter -> shape),
					"square") == 0))
		draw_square(info, frame_width, frame_height, filter, x_axis,
				y_axis);
	else if (g_ascii_strcasecmp((filter -> shape), "rectangle") == 0)
		draw_rectangle(info, frame_width, frame_height, filter, x_axis,
				y_axis);
	else if (g_ascii_strcasecmp((filter -> shape), "circle") == 0)
		draw_circle(info, frame_width, frame_height, filter, x_axis,
				y_axis);
	else if (g_ascii_strcasecmp((filter -> shape), "triangle") == 0)
		draw_triangle(info, frame_width, frame_height, filter, x_axis,
				y_axis);
}
	void
get_nv12_color_values(const gchar *color_name, gint *y, gint *u, gint *v) {

	if (g_ascii_strcasecmp(color_name, "red") == 0) {
		*y = 16;
		*u = 85;
		*v = 255;
	} else if (g_ascii_strcasecmp(color_name, "green") == 0) {
		*y = 150;
		*u = 44;
		*v = 21;
	} else if (g_ascii_strcasecmp(color_name, "blue") == 0) {
		*y = 29;
		*u = 255;
		*v = 107;
	} else {
		g_warning("Invalid color input\n");
	}

}

	int
draw_square(GstMapInfo info, gint frame_width, gint frame_height, GstDrawShape
		*filter, gint x_axis, gint y_axis) {

	gint Y, U, V, temp, i1;
	gfloat alpha;
	gint half_size = filter->shape_size / 2;
	gint rect_left, rect_bottom, rect_right, rect_top;
	guint8 *y_plane, *uv_plane;

	if (filter -> shape_color)
		get_nv12_color_values(filter -> shape_color, &Y, &U, &V);
	else
		get_nv12_color_values("red", &Y, &U, &V);

     	rect_left = MAX(x_axis - half_size, 0);
      	rect_right = MIN(x_axis + half_size, frame_width - 1);
    	rect_top = MAX(y_axis - half_size, 0);
        rect_bottom = MIN(y_axis + half_size, frame_height - 1);
	if (rect_left == 0 || rect_right == frame_width - 1 || rect_top == 0
			|| rect_bottom == frame_height - 1) {
		if (!filter->strict_mode)
			g_warning("Out of range coordinates found");
		else
			g_error("Out of range coordinates found\n");
	}
        y_plane = info.data;
        uv_plane = y_plane + frame_width * frame_height;

	if (!(filter->fill_mode) || (g_ascii_strcasecmp((filter->fill_mode),
					"no-fill") == 0)) {
		gint y, x, uv_index;
		for (y = rect_top; y <= rect_bottom; y++) {
			for (x = rect_left; x <= rect_right; x++) {
				if (y == rect_top || y == rect_bottom) {
					y_plane[y * frame_width + x] = Y;
					if (y % 2 == 0 && x % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
					} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = U;
						uv_plane[uv_index] = V;
					}
				}
				else if (x == rect_left || x == rect_right) {
					y_plane[y * frame_width + x] = Y;
					if (y % 2 == 0 && x % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;

					} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = U;
						uv_plane[uv_index] = V;
					}
				}
			}
		}
	} else if (g_ascii_strcasecmp((filter->fill_mode), "copy") == 0) {
		gint newx_axis = 0, newy_axis = 0;
		gint newrect_left, newrect_bottom, newrect_right, newrect_top;
		gint top_offset, left_offset, y1, y2, x1, x2;
		gchar *coordinates;
		gint uv_index1, uv_index2;
	        coordinates = g_strdup(filter -> copy_coordinates);
		if (filter -> copy_coordinates) {
			for (i1 = 1; *(coordinates + i1) != ','; i1++) {
				newx_axis = (newx_axis * 10) + (*(coordinates + i1) - '0');
			}

			for (; *(coordinates + i1) != '>'; i1++) {
				if (*(coordinates + i1) == ',')
					continue;
				newy_axis = (newy_axis * 10) +
					(*(coordinates + i1) - '0');
			}
		} else {
			if (!filter->strict_mode)
				g_warning("copy coordinates not found using 0,0 as coordinates");
			else
				g_error("Copy coordinates not found\n");
		}
	     	newrect_left = MAX(newx_axis - half_size, 0);
	        newrect_right = MIN(newx_axis + half_size, frame_width - 1);
	    	newrect_top = MAX(newy_axis - half_size, 0);
	        newrect_bottom = MIN(newy_axis + half_size, frame_height - 1);
		if (newrect_left == 0 || newrect_right == frame_width - 1 || newrect_top == 0 || newrect_bottom == frame_height - 1) {
			if (!filter->strict_mode)
				g_warning("Out of range coordinates found for copy coordinates");
			else
				g_error("Out of range coordinates founr for copy coordinates\n");
		}
		for (top_offset = 0; top_offset <= (newrect_bottom - newrect_top); top_offset++) {
			for (left_offset = 0; left_offset <= (newrect_right - newrect_left); left_offset++) {
				y1 = rect_top + top_offset;
				x1 = rect_left + left_offset;
				y2 = newrect_top + top_offset;
				x2 = newrect_left + left_offset;
			        Y = y_plane[y1 * frame_width + x1];

				if (!(filter->alpha) || (filter->alpha) == -1) {
					Y = y_plane[y2 * frame_width + x2];
					y_plane[y1 * frame_width + x1] = Y;
					if (y1 % 2 == 0 || x1 % 2 == 0 || y2 % 2 == 0 || x2 % 2 == 0) {
						uv_index1 = (y2 / 2) * frame_width + x2;
						uv_index2 = (y1 / 2) * frame_width + x1;
						U = uv_plane[uv_index1];
						uv_plane[uv_index2] = U;
						V = uv_plane[uv_index1 + 1];
						uv_plane[uv_index2 + 1] = V;
					}
				} else {
					alpha = (gfloat)((filter->alpha) / 100.0);
					Y = y_plane[y2 * frame_width + x2];
					temp = y_plane[y1 * frame_width + x1];
					y_plane[y1 * frame_width + x1] = ((Y * alpha) + ((1.0 - alpha) * temp));

					if (y1 % 2 == 0 || x1 % 2 == 0 || y2 % 2 == 0 || x2 % 2 == 0) {
						uv_index1 = (y2 / 2) * frame_width + x2;
						uv_index2 = (y1 / 2) * frame_width + x1;
						U = uv_plane[uv_index1];
						temp = uv_plane[uv_index2];
						uv_plane[uv_index2] = ((U * alpha) + ((1.0 - alpha) * temp));
						V = uv_plane[uv_index1 + 1];
						temp = uv_plane[uv_index2 + 1];
						uv_plane[uv_index2 + 1] = ((V * alpha) + ((1.0 - alpha) * temp));
					}
				}
			}
		}
	} else if (g_ascii_strcasecmp((filter->fill_mode), "color") == 0) {
		gint y, x, uv_index;
		for (y = rect_top; y <= rect_bottom; y++) {
			for (x = rect_left; x <= rect_right; x++) {
				if (!(filter->alpha) || (filter->alpha) == -1) {
					y_plane[y * frame_width + x] = Y;
					if (y % 2 == 0 && x % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
					}else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = U;
						uv_plane[uv_index] = V;
					}
				} else {
					alpha = (gfloat)((filter->alpha) / 100.0f);
					y_plane[y * frame_width + x] = (((1.0f - (alpha)) * (y_plane[y * frame_width + x]))) + (Y * alpha);
					if (y % 2 == 0 && x % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = (((1.0f - (alpha)) * (uv_plane[uv_index]))) + (U * alpha);
						uv_plane[uv_index + 1] = (((1.0f - (alpha)) * (uv_plane[uv_index + 1]))) + (V * alpha);
					}else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = (((1.0f - (alpha)) * (uv_plane[uv_index]))) + (U * alpha);
						uv_plane[uv_index] = (((1.0f - (alpha)) * (uv_plane[uv_index + 1]))) + (V * alpha);
					}
				}

			}
		}
	} else {
		if (!filter->strict_mode)
			g_warning("Invalid fill mode operation");

		else
			g_error("Invalid fill-mode entered\n");
	}
	return 0;
}

	int
draw_rectangle(GstMapInfo info, gint frame_width, gint frame_height,
		GstDrawShape *filter, gint x_axis, gint y_axis) {
	gint Y, U, V, temp, i1;
	gfloat alpha;
	gint half_size = filter->shape_size / 2;

	if (filter -> shape_color)
		get_nv12_color_values(filter -> shape_color, &Y, &U, &V);
	else
		get_nv12_color_values("red", &Y, &U, &V);

	gint rect_left   = MAX(x_axis - (half_size * 2), 0);
	gint rect_right  = MIN(x_axis + (half_size * 2), frame_width - 1);
	gint rect_top    = MAX(y_axis - half_size, 0);
	gint rect_bottom = MIN(y_axis + half_size, frame_height - 1);

	if (rect_left == 0 || rect_right == frame_width - 1 || rect_top == 0 || rect_bottom == frame_height - 1) {
		if (!filter->strict_mode)
			g_warning("Out of range coordinates found");
		else
			g_error("Out of range coordinates found\n");
	}
	guint8 *y_plane = info.data;
	guint8 *uv_plane = y_plane + frame_width * frame_height;

	if (!(filter->fill_mode) || (g_ascii_strcasecmp((filter->fill_mode), "no-fill") == 0)) {
		for (gint y = rect_top; y <= rect_bottom; y++) {
			for (gint x = rect_left; x <= rect_right; x++) {
				if (y == rect_top || y == rect_bottom) {
					y_plane[y * frame_width + x] = Y;
					if (y % 2 == 0 && x % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
					} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = U;
						uv_plane[uv_index] = V;
					}
				}
				else if (x == rect_left || x == rect_right) {
					y_plane[y * frame_width + x] = Y;
					if (y % 2 == 0 && x % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
					} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = U;
						uv_plane[uv_index] = V;
					}

				}
			}
		}
	} else if (g_ascii_strcasecmp((filter->fill_mode), "copy") == 0) {
		gint newx_axis = 0, newy_axis = 0;
		gchar *coordinates = g_strdup(filter -> copy_coordinates);

		if (filter -> copy_coordinates) {
			for (i1 = 1; *(coordinates + i1) != ','; i1++) {
				newx_axis = (newx_axis * 10) + (*(coordinates + i1) - '0');
			}

			for (; *(coordinates + i1) != '>'; i1++) {
				if (*(coordinates + i1) == ',')
					continue;
				newy_axis = (newy_axis * 10) + (*(coordinates + i1) - '0');
			}
		} else {
			if (!filter->strict_mode)
				g_warning("copy coordinates not found using 0,0 as coordinates");
			else
				g_error("Copy coordinates not found\n");
		}

		gint newrect_left   = MAX(newx_axis - (half_size * 2), 0);
		gint newrect_right  = MIN(newx_axis + (half_size * 2), frame_width - 1);
		gint newrect_top    = MAX(newy_axis - half_size, 0);
		gint newrect_bottom = MIN(newy_axis + half_size, frame_height - 1);
		if (newrect_left == 0 || newrect_right == frame_width - 1 || newrect_top == 0 || newrect_bottom == frame_height - 1) {
			if (!filter->strict_mode)
				g_warning("Out of range coordinates found for copy coordinates");
			else
				g_error("Out of range coordinates founr for copy coordinates\n");

		}
		gint top_offset, left_offset, y1, y2, x1, x2;
		for (top_offset = 0; top_offset <= (rect_bottom -  rect_top); top_offset++) {
			for (left_offset = 0; left_offset <= (rect_right - rect_left); left_offset++) {
				y1 = rect_top + top_offset;
				x1 = rect_left + left_offset;
				y2 = newrect_top + top_offset;
				x2 = newrect_left + left_offset;
				if (!(filter->alpha) || (filter->alpha) == -1) {
					Y = y_plane[y2 * frame_width + x2];
					y_plane[y1 * frame_width + x1] = Y;
					if (y1 % 2 == 0 || x1 % 2 == 0 || y2 % 2 == 0 || x2 % 2 == 0) {
						gint uv_index1 = (y2 / 2) * frame_width + x2;
						gint uv_index2 = (y1 / 2) * frame_width + x1;
						U = uv_plane[uv_index1];
						uv_plane[uv_index2] = U;
						V = uv_plane[uv_index1 + 1];
						uv_plane[uv_index2 + 1] = V;
					}
				} else {
					alpha = (gfloat)((filter->alpha) / 100.0);
					temp = y_plane[y1 * frame_width + x1];
					Y = y_plane[y2 * frame_width + x2];
					y_plane[y1 * frame_width + x1] = ((Y * alpha) + ((1.0 - alpha) * temp));
					if (y1 % 2 == 0 || x1 % 2 == 0 || y2 % 2 == 0 || x2 % 2 == 0) {
						gint uv_index1 = (y2 / 2) * frame_width + x2;
						gint uv_index2 = (y1 / 2) * frame_width + x1;
						U = uv_plane[uv_index1];
						temp = uv_plane[uv_index2];
						uv_plane[uv_index2] = ((U * alpha) + ((1.0 - alpha) * temp));
						V = uv_plane[uv_index1 + 1];
						temp = uv_plane[uv_index2 + 1];
						uv_plane[uv_index2 + 1] = ((V * alpha) + ((1.0 - alpha) * temp));
					}
				}
			}
		}

	} else if (g_ascii_strcasecmp((filter->fill_mode), "color") == 0) {
		for (gint y = rect_top; y <= rect_bottom; y++) {
			for (gint x = rect_left; x <= rect_right; x++) {
				if (!(filter->alpha) || (filter->alpha) == -1) {
					y_plane[y * frame_width + x] = Y;
					if (y % 2 == 0 && x % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
					} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = U;
						uv_plane[uv_index] = V;
					}
				} else {
					alpha = (gfloat)((filter->alpha) / 100.0);
					temp = y_plane[y * frame_width + x];
					y_plane[y * frame_width + x] = ((Y * alpha) + ((1 - alpha) * temp));
					if (y % 2 == 0 && x % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = ((U * alpha) + ((1 - alpha) * (uv_plane[uv_index])));
						uv_plane[uv_index + 1] = ((V * alpha) + ((1 - alpha) * (uv_plane[uv_index + 1])));
					} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index + 1] = ((U * alpha) + ((1 - alpha) * (uv_plane[uv_index + 1])));
						uv_plane[uv_index] = ((V * alpha) + ((1 - alpha) * (uv_plane[uv_index])));
					}
				}
			}
		}
	} else {
		if (!filter->strict_mode)
			g_warning("Invalid fill mode operation");
		else
			g_error("Invalid fill-mode entered\n");
	}
	return 0;

}

	int
draw_circle(GstMapInfo info, gint frame_width, gint frame_height, GstDrawShape
		*filter, gint x_axis, gint y_axis) {
	gint Y, U, V, temp, i1;
	gfloat alpha;
	gint radius = filter->shape_size / 2;

	if (filter->shape_color)
		get_nv12_color_values(filter->shape_color, &Y, &U, &V);
	else
		get_nv12_color_values("red", &Y, &U, &V);

	gint rect_left = MAX(x_axis - radius, 0);
	gint rect_right = MIN(x_axis + radius, frame_width - 1);
	gint rect_top = MAX(y_axis - radius, 0);
	gint rect_bottom = MIN(y_axis + radius, frame_height - 1);
	if (rect_left == 0 || rect_right == frame_width - 1 || rect_top == 0 || rect_bottom == frame_height - 1) {
		if (!filter->strict_mode)
			g_warning("Out of range coordinates found");
		else
			g_error("Out of range coordinates found\n");
	}

	guint8 *y_plane = info.data;
	guint8 *uv_plane = y_plane + frame_width * frame_height;
	gint c1, cx1;
	if (!(filter->fill_mode) || (g_ascii_strcasecmp(filter->fill_mode, "no-fill") == 0)) {
		gint x, y;
		for (gint i = 0; i <= (frame_width); i++) {
			x = x_axis + (radius * (cos(i)));
			y = y_axis + (radius * (sin(i)));
			c1 = ((y_axis - y) + (x_axis - x));
			cx1 = sqrt(c1);
			if (radius >= cx1 || radius <= cx1) {
				y_plane[y * frame_width + x] = Y;
				if (y % 2 == 0 || x % 2 == 0) {
						if (x % 2 != 0)
							x += 1;
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
				} else if ((y + 1) % 2 == 0 || ((x + 1) % 2 == 0)) {
						if (x % 2 != 0)
                                                        x += 1;
						gint uv_index = (y / 2) * frame_width + x;
						uv_plane[uv_index] = U;
						uv_plane[uv_index + 1] = V;
				}
			}
		}
	} else if (g_ascii_strcasecmp(filter->fill_mode, "color") == 0) {
		for (gint y = rect_top; y <= rect_bottom; y++) {
			for (gint x = rect_left; x <= rect_right; x++) {
				gint dx = x - x_axis;
				gint dy = y - y_axis;
				if (dx * dx + dy * dy <= radius * radius) {
					if (!(filter->alpha) || (filter->alpha) == -1) {
						y_plane[y * frame_width + x] = Y;
						if (y % 2 == 0 || x % 2 == 0) {
							gint uv_row = y / 2;
							gint uv_col = x & ~1;
							gint uv_index = uv_row * frame_width + uv_col;
							uv_plane[uv_index] = U;
							uv_plane[uv_index + 1] = V;
						}
					} else {
						alpha = (gfloat)((filter->alpha) / 100.0);
						temp = y_plane[y * frame_width + x];
						y_plane[y * frame_width + x] = ((Y * alpha) + ((1 - alpha) * temp));
						if (y % 2 == 0 || x % 2 == 0) {
							gint uv_row = y / 2;
							gint uv_col = x & ~1;
							gint uv_index = uv_row * frame_width + uv_col;
							uv_plane[uv_index] = ((U * alpha) + ((1 - alpha) * (uv_plane[uv_index])));
							uv_plane[uv_index + 1] = ((V * alpha) + ((1 - alpha) * (uv_plane[uv_index + 1])));
						}
					}
				}
			}
		}
	} else if (g_ascii_strcasecmp(filter->fill_mode, "copy") == 0) {
		gint newx_axis = 0, newy_axis = 0;
		gchar *coordinates = g_strdup(filter->copy_coordinates);
		if (filter->copy_coordinates) {
			for (i1 = 1; *(coordinates + i1) != ','; i1++) {
				newx_axis = (newx_axis * 10) +
					(*(coordinates + i1) - '0');
			}
			for (; *(coordinates + i1) != '>'; i1++) {
				if (*(coordinates + i1) == ',') continue;
				newy_axis = (newy_axis * 10) + (*(coordinates + i1) - '0');
			}
		} else {
			if (!filter->strict_mode)
				g_warning("copy coordinates not found using 0,0 as coordinates");
			else
				g_error("Copy coordinates not found\n");
		}
		gint newrect_left = MAX(newx_axis - radius, 0);
		gint newrect_right = MIN(newx_axis + radius, frame_width - 1);
		gint newrect_top = MAX(newy_axis - radius, 0);
		gint newrect_bottom = MIN(newy_axis + radius, frame_height - 1);
		if (newrect_left == 0 || newrect_right == frame_width - 1 || newrect_top == 0 || newrect_bottom == frame_height - 1) {
			if (!filter->strict_mode)
				g_warning("Out of range coordinates found for copy coordinates");
			else
				g_error("Out of range coordinates founr for copy coordinates\n");
		}

		for (gint top_offset = 0; top_offset <= (rect_bottom - rect_top); top_offset++) {
			for (gint left_offset = 0; left_offset <= (rect_right - rect_left); left_offset++) {
				gint y1 = rect_top + top_offset;
				gint x1 = rect_left + left_offset;
				gint y2 = newrect_top + top_offset;
				gint x2 = newrect_left + left_offset;

				gint dx = x2 - newx_axis;
				gint dy = y2 - newy_axis;

				if (dx * dx + dy * dy <= radius * radius) {
					if (!(filter->alpha) || (filter->alpha) == -1) {
						Y = y_plane[y2 * frame_width + x2];
						y_plane[y1 * frame_width + x1] = Y;
						if (y1 % 2 == 0 || x1 % 2 == 0 || y2 % 2 == 0 || x2 % 2 == 0) {
							if (x1 % 2 != 0)
								x1 += 1;
							if (x2 % 2 != 0)
								x2 += 1;
							gint uv_index1 = (y2 / 2) * frame_width + x2;
							gint uv_index2 = (y1 / 2) * frame_width + x1;
							uv_plane[uv_index2] = uv_plane[uv_index1];
							uv_plane[uv_index2 + 1] = uv_plane[uv_index1 + 1];
						}
					} else {
						alpha = (gfloat)((filter->alpha) / 100.0);
						temp = y_plane[y1 * frame_width + x1];
						Y = y_plane[y2 * frame_width + x2];
						y_plane[y1 * frame_width + x1] = ((Y * alpha) + ((1 - alpha) * temp));
						if (y1 % 2 == 0 || x1 % 2 == 0 || y2 % 2 == 0 || x2 % 2 == 0) {
							if (x1 % 2 != 0)
								x1 += 1;
							if (x2 % 2 != 0)
								x2 += 1;
							gint uv_index1 = (y2 / 2) * frame_width + x2;
							gint uv_index2 = (y1 / 2) * frame_width + x1;
							temp = uv_plane[uv_index2];
                                                	U = uv_plane[uv_index1];
							uv_plane[uv_index2] = ((U * alpha) + ((1 - alpha) * temp));
							temp = uv_plane[uv_index2 + 1];
                                                        V = uv_plane[uv_index1 + 1];
							uv_plane[uv_index2 + 1] = ((V * alpha) + ((1 - alpha) * temp));
						}
					}
				}
			}
		}
	} else {
		if (!filter->strict_mode)
			g_warning("Invalid fill mode operation");
		else
			g_error("Invalid fill-mode entered\n");
	}
	return 0;
}

	int
draw_triangle(GstMapInfo info, gint frame_width, gint frame_height,
		GstDrawShape *filter, gint x_axis, gint y_axis) {
	gint Y, U, V;
	gint i1;
	gint input = filter->shape_size;
	gint height = (input / 2) + input;
	gint length = 1.154 * height;

	if (filter -> shape_color)
		get_nv12_color_values(filter -> shape_color, &Y, &U, &V);
	else
		get_nv12_color_values("red", &Y, &U, &V);
	gint bl_y, bl_x, br_y, br_x, bt_x, bt_y, offset, x, y, uv_index;
	bl_y = MAX(0, MIN(y_axis + (input / 2), frame_height - 1));
	bl_x = MAX(0, MIN(x_axis - (length / 2), frame_width - 1));
	br_y = bl_y;
	br_x = MAX(0, MIN(x_axis + (length / 2), frame_width - 1));
	bt_y = MAX(0, y_axis - input);
	bt_x = MAX(0, MIN(x_axis, frame_width - 1));

	if (bl_y == 0 || bl_y == frame_height - 1 || bl_x == 0 || bl_x == frame_width - 1 || br_y == 0 || br_y == frame_height - 1 || br_x == 0 || br_x == frame_width - 1 || bt_y == 0 || bt_x == 0 || bt_x == frame_width - 1) {
		if (!filter->strict_mode)
			g_warning("Out of range coordinates found");
		else
			g_error("Out of range coordinates found\n");
	}
	guint8 *y_plane = info.data;
	guint8 *uv_plane = y_plane + frame_width * frame_height;
	if (!(filter->fill_mode) || (g_ascii_strcasecmp((filter->fill_mode), "no-fill") == 0)) {
		gfloat slope;
		// draw bt -> bl
		for (offset = 0; offset <= (bt_x - bl_x); offset++) {
			x = bt_x - offset;
			slope = (gfloat)(bl_y - bt_y) / (gfloat)(bl_x - bt_x);
			y = slope * (x - bt_x) + bt_y;
			y_plane[y * frame_width + x] = Y;
			x = x & ~1;
			y = y & ~1;

			gint uv_index = (y / 2) * frame_width + x;
			if ((gint)(y % 2) == 0 || (gint)(x % 2) == 0) {
				uv_index = (y / 2) * frame_width + x;
				uv_plane[uv_index] = U;
				uv_plane[uv_index + 1] = V;
			}
		}
		for (offset = 0; offset <= (br_x - bt_x); offset++) {
			x = bt_x + offset;
			slope = (gfloat)(br_y - bt_y) / (gfloat)(br_x - bt_x);
			y = (gint)(slope * (x - bt_x) + bt_y);

			if (x >= 0 && x < frame_width && y >= 0 && y < frame_height) {
				y_plane[y * frame_width + x] = Y;
				x = x & ~1;
				y = y & ~1;
				if ((gint)(y % 2) == 0 || (gint)(x % 2) == 0) {
					uv_index = (y / 2) * frame_width + x;
					uv_plane[uv_index] = U;
					uv_plane[uv_index + 1] = V;
				}
			}
		}
		for (offset = 0; offset <= length; offset++) {
			x = bl_x + offset; // bl -> br
			y = (((br_y - bl_y)/(br_x - bl_x)) * (x - bl_x)) + bl_y;
			y_plane[y * frame_width + x] = Y;
			if (y % 2 == 0 && x % 2 == 0) {
				uv_index = (y / 2) * frame_width + x;
				uv_plane[uv_index] = U;
				uv_plane[uv_index + 1] = V;
			} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
				uv_index = (y / 2) * frame_width + x;
				uv_plane[uv_index + 1] = U;
				uv_plane[uv_index] = V;
			}
		}
	}
	else if (g_ascii_strcasecmp((filter->fill_mode), "color") == 0) {
		gint x, y, cx1, cx2, temp;
		gfloat alpha;
		gfloat c1, c2;
		for (y = bt_y; y <= (br_y); y++) {
			for (x = bl_x; x <= (br_x); x++) {
				c1 = ((gfloat)(bl_y - bt_y)/(gfloat)(bl_x - bt_x));
				cx1 = (gint)(c1* (x - bt_x) + bt_y);
				c2 = ((gfloat)(br_y - bt_y)/(gfloat)(br_x - bt_x));
				cx2 = (gint)(c2* (x - bt_x) + bt_y);
				if ((y >= cx1 || y <= cx2) && (y <= cx1 || y >= cx2)) {
					if (!(filter->alpha) || (filter->alpha) == -1) {
						y_plane[y * frame_width + x] = Y;
						if (y % 2 == 0 && x % 2 == 0) {
							uv_index = (y / 2) * frame_width + x;
							uv_plane[uv_index] = U;
							uv_plane[uv_index + 1] = V;
						} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
							uv_index = (y / 2) * frame_width + x;
							uv_plane[uv_index - 1] = U;
							uv_plane[uv_index] = V;
						}
					} else {
						alpha = (gfloat)((filter->alpha) / 100.0);
						temp = y_plane[y * frame_width + x];
						y_plane[y * frame_width + x]
						= ((Y * alpha) + temp * (1 - alpha));
						if (y % 2 == 0 && x % 2 == 0) {
							uv_index = (y / 2) * frame_width + x;
							uv_plane[uv_index] = ((U * alpha) + ((uv_plane[uv_index]) * (1 - alpha)));
							uv_plane[uv_index + 1] = ((V * alpha) + ((uv_plane[uv_index + 1]) * (1 - alpha)));
						} else if ((y + 1) % 2 == 0 && (x + 1) % 2 == 0) {
							uv_index = (y / 2) * frame_width + x;
							uv_plane[uv_index - 1] = ((U * alpha) + ((uv_plane[uv_index - 1]) * (1 - alpha)));
                                                        uv_plane[uv_index] = ((V * alpha) + ((uv_plane[uv_index]) * (1 - alpha)));
						}
					}

				}
			}
		}
	}
	else if (g_ascii_strcasecmp((filter->fill_mode), "copy") == 0) {
		gint x, y, cx1, cx2, newx, newy, newcx1, newcx2, newuv_index;
		gint newx_axis = 0 , newy_axis = 0, temp;
		gfloat c1, c2, newc1, newc2, alpha;
		if (filter -> copy_coordinates) {
			gchar *coordinates = g_strdup(filter -> copy_coordinates);
			for (i1 = 1; *(coordinates + i1) != ','; i1++) {
				newx_axis = (newx_axis * 10) + (*(coordinates + i1) - '0');
			}
			for (; *(coordinates + i1) != '>'; i1++) {
				if (*(coordinates + i1) == ',')
					continue;
				newy_axis = (newy_axis * 10) + (*(coordinates + i1) - '0');
			}
		} else {
			if (!filter->strict_mode)
				g_warning("copy coordinates not found using 0,0 as coordinates");
			else
				g_error("Copy coordinates not found\n");
		}

		gint newbl_y, newbl_x, newbr_y, newbr_x, newbt_x, newbt_y;
		newbl_y = MAX(0, MIN(newy_axis + (input / 2), frame_height - 1));
		newbl_x = MAX(0, MIN(newx_axis - (length / 2), frame_width - 1));
		newbr_y = newbl_y;
		newbr_x = MAX(0, MIN(newx_axis + (length / 2), frame_width - 1));
		newbt_y = MAX(0, newy_axis - input);
		newbt_x = MAX(0, MIN(newx_axis, frame_width - 1));

		if (newbl_y == 0 || newbl_y == frame_height - 1 || newbl_x == 0 || newbl_x == frame_width - 1 || newbr_y == 0 || newbr_y == frame_height - 1 || newbr_x == 0 || newbr_x == frame_width - 1 || newbt_y == 0 || newbt_x == 0 || newbt_x == frame_width - 1) {
			if (!filter->strict_mode)
				g_warning("Out of range coordinates found for copy coordinates");
			else
				g_error("Out of range coordinates founr for copy coordinates\n");
		}

		for (newy = newbt_y, y = bt_y; y <= br_y && newy <= newbr_y; y++, newy++) {
			for (x = bl_x, newx = newbl_x; x <= br_x && newx <= newbr_x; x++, newx++) {
				newc1 = ((gfloat)(newbl_y - newbt_y) / (gfloat)(newbl_x - newbt_x));
				newcx1 = (gint)(newc1 * (newx - newbt_x) + newbt_y);
				newc2 = ((gfloat)(newbr_y - newbt_y) / (gfloat)(newbr_x - newbt_x));
				newcx2 = (gint)(newc2 * (newx - newbt_x) + newbt_y);

				c1 = ((gfloat)(bl_y - bt_y)/(gfloat)(bl_x - bt_x));
				cx1 = (gint)(c1* (x - bt_x) + bt_y);
				c2 = ((gfloat)(br_y - bt_y)/(gfloat)(br_x - bt_x));
				cx2 = (gint)(c2* (x - bt_x) + bt_y);
				if ((newy >= newcx1 || newy <= newcx2) && (newy <= newcx1 || newy >= newcx2)) {
					Y = y_plane[newy * frame_width + newx];
					if (newy % 2 == 0 && newx % 2 == 0) {
						newuv_index = (newy / 2) * frame_width + newx;
						U = uv_plane[newuv_index];
						V = uv_plane[newuv_index + 1];
					}
				}
				if ((y >= cx1 || y <= cx2) && (y <= cx1 || y >= cx2)) {
					if (!(filter->alpha) || (filter->alpha) == -1) {
						y_plane[y * frame_width + x] = Y;
						if (y % 2 == 0 && x % 2 == 0) {
							uv_index = (y / 2) * frame_width + x;
							uv_plane[uv_index] = U;
							uv_plane[uv_index + 1] = V;
						}
					} else {
						alpha = (gfloat)((filter->alpha) / 100.0);
						temp = y_plane[y * frame_width + x];
						y_plane[y * frame_width + x]
						= ((Y * alpha) + ((1 - alpha) * temp));
						if (y % 2 == 0 && x % 2 == 0) {
							uv_index = (y / 2) * frame_width + x;
							uv_plane[uv_index] = ((U * alpha) + ((1 - alpha) * (uv_plane[uv_index])));
							uv_plane[uv_index + 1] = ((V * alpha) + ((1 - alpha) * (uv_plane[uv_index + 1])));
						}
					}
				}
			}
		}

	} else {
		if (!filter->strict_mode)
			g_warning("Invalid fill mode operation");
		else
			g_error("Invalid fill-mode entered\n");
	}

	return 0;
}


/* entry point to initialize the plug-in
 * initialize the plug-in itself
 * register the element factories and other features
 */
	static gboolean
drawshape_init (GstPlugin * drawshape)
{
	/* debug category for filtering log messages
	 *
	 * exchange the string 'Template drawshape' with your description
	 */
	GST_DEBUG_CATEGORY_INIT (gst_draw_shape_debug, "drawshape",
			0, "To draw the shapes on live video stream");
	return gst_element_register (drawshape, "drawshape", GST_RANK_NONE,
			GST_TYPE_DRAWSHAPE);
}

/* PACKAGE: this is usually set by meson depending on some _INIT macro
 * in meson.build and then written into and defined in config.h, but we can
 * just set it ourselves here in case someone doesn't use meson to
 * compile this code. GST_PLUGIN_DEFINE needs PACKAGE to be defined.
 */
#ifndef PACKAGE
#define PACKAGE "myfirstdrawshape"
#endif

/* gstreamer looks for this structure to register drawshapes
 *
 * exchange the string 'Template drawshape' with your drawshape description
 */
GST_PLUGIN_DEFINE (
		GST_VERSION_MAJOR,
		GST_VERSION_MINOR,
		drawshape,
		"To draw shapes on the running video stream according to the"
		" input",
		drawshape_init,
		PACKAGE_VERSION,
		  "LGPL",
		  "GStreamer",
		  "http://gstreamer.net/"

		)

