# notes from adobe pdf reference v1.7

## coordinate systems

the coordinate space is determined by three parameters:

- the location of the origin
- the orientation of the $x$ and $y$ axes
- the lengths of of the units along each axis

the device space is the coordinate system of that particular
device. it varies from device to device and designing a pdf
for a particular device space would result in a can of worms.

this is the reason we define a universal space called the user
space which any device can use to map the pdf into its own
device space before performing operations like printing, editing,
etc. the lengths of units along the axes is set by **UserUnit**.
by default, it is set to $1/72$ of an inch (a point). this coordinate
system is called the default user space.

conceptually, the user space is an infinite plane. we clip a part of
the plane and use as the page of the pdf. the rectangular region that
is to be shown is defined by the **CropBox**.
the transformation from user space to device space is defined
by the _current transformation matrix_ (CTM).

there are other types of spaces like
_text space_
(uses _text matrix_ to map the text space to user space),
_glyph space_
(uses _font matrix_ to map the glyph space to the user space),
_image space_ (uses a pre-defined transformation matrix which
cannot be changed),
_form space_
(uses _form matrix_ to map the form space to the user space), etc.

the transformation matrices look like
$\begin{bmatrix}a & b & c & d & e & f\end{bmatrix}$
(basically a flattened version of the homography matrix for affine
transformations).

- translation is specified as
  $\begin{bmatrix}1 & 0 & 0 & 1 & t_x & t_y\end{bmatrix}$
- scaling is specified as
  $\begin{bmatrix}s_x & 0 & 0 & s_y & 0 & 0\end{bmatrix}$
- rotations are specified as
  $\begin{bmatrix}\cos(t) & \sin(t) & -\sin(t) & \cos(t) & 0 & 0\end{bmatrix}$
- skewing is specified as
  $\begin{bmatrix}1 & \tan(a) & \tan(b) & 1 & 0 & 0\end{bmatrix}$

the order in which these transformations are applied is very
important (recall, matrix multiplication is not commutative).
otherwise the axes of the coordinate system might get
messed up.
transformations should generally be done in the following order:

1. translate
2. rotate
3. scale or skew

> we apply transformations on the coordinate system, not graphics
> objects.

the point system is of the form $\begin{pmatrix}x & y & 1\end{pmatrix}$,
basically the transposed version of coordinates in
real projective plane which is a bit weird lol. even the
transformation matrix is a transpose of the homography matrix

$$\begin{pmatrix}
a & b & 0 \\
c & d & 0 \\
e & f & 1 \\
\end{pmatrix}$$

and the transformation is expressed as

$$\begin{pmatrix}x' & y' & 1\end{pmatrix}
= \begin{pmatrix}x & y & 1\end{pmatrix}
\begin{pmatrix}
a & b & 0 \\
c & d & 0 \\
e & f & 1 \\
\end{pmatrix}$$

but why, lol? the transformations are written as maps from the
transformed coordinate system to the original coordinate system.
why on earth would someone do this, lol?

## graphics state

every page has a graphics state which is initialized at the beginning
of each page, which other graphics operators shall use.
there are a lot of graphics state parameters which you can refer
from table 4.2, pg 210. i'm only going to mention only two.

| parameter     | type     | value                                                                                        |
| ------------- | -------- | -------------------------------------------------------------------------------------------- |
| CTM           | array    | the current transformation matrix                                                            |
| clipping path | internal | the current clipping path which defines the boundary again which all output is to be cropped |

the graphics state is maintained in a LIFO data structure called the
graphics state stack.

- the operator **q** pushes a copy of the entire graphics state into
  the stack
- the operator **Q** restores the graphics state to
  its former value by popping it from the stack
- the operator **cm** multiplies the ctm
  $\begin{bmatrix}a & b & c & d & e & f\end{bmatrix}$

there are a bunch of other graphics operators but we don't discuss
about them here.

## page tree

the pages of a document are accessed through the page tree which
contains the ordering of the pages. the page tree contains nodes
of two types, intermediate nodes called page tree nodes, and
leaf nodes called page objects. the most important key of a
page tree node is **Type**.

| key  | type | value                                                                         |
| ---- | ---- | ----------------------------------------------------------------------------- |
| Type | name | type of the pdf object of this dictionary; must be Pages for a page tree node |

here are a few important page objects that are frequently needed:

| key       | type            | value                                                                                                  |
| --------- | --------------- | ------------------------------------------------------------------------------------------------------ |
| Type      | name            | is Page for a page object                                                                              |
| Resources | dictionary      | a dictionary containing resources required by the page                                                 |
| MediaBox  | rectangle       | a rectangle defining the physical boundaries of the physical medium on which the page is to be printed |
| CropBox   | rectangle       | a rectangle defining the visible region of the default user space                                      |
| TrimBox   | rectangle       | a rectangle defining the intended dimensions after trimming                                            |
| Contents  | stream or array | a content stream describing the content of the page                                                    |
| Rotate    | integer         | the number of degrees by which the page should be rotated (must be a multiple of 90)                   |

one can inherit properties from the **Pages** page tree node into the
**Page** page objects.

## form XObjects

an XObject is a pdf content stream that has a self-contained description
of any sequence of graphics objects. the same form XObject can be used
multiple times to print the same thing, up to change in graphics state.
this is what helps us to copy form XObjects from the initial pdf, apply
transformations, and then apply a CTM and them print it into the
new pdf. the form XObject can be printed using the **Do** operator.
each form XObject is defined in its own coordinate system, called
the form space.

a few important form XObject dictionary entries are:

| key       | type       | value                                                                               |
| --------- | ---------- | ----------------------------------------------------------------------------------- |
| Type      | name       | type of the pdf object this dictionary describes; must be XObject for form XObjects |
| Subtype   | name       | type of the pdf object this dictionary describes; must be Form for form XObjects    |
| BBox      | rectangle  | a rectangle giving the coordinates of the XObject's bounding box                    |
| Matrix    | array      | an array of six number specifying the form transformation matrix                    |
| Resources | dictionary | a dictionary specifying resources required by the form XObject, e.g., fonts, etc.   |

we have other types of XObjects other than form XObjects, but we don't discuss
them here. also, it is important to note that we must make a copy of
**Resources** in form XObjects instead of using a reference XObject
since that would just create a reference to the original pdf which
would cause problems when the original pdf is renamed, moved, or deleted.

## links

### annotations

annotations are presented in a page object using annotation dictionaries.
here are a few important keys for representing an annotation:

| key      | type        | value                                                                                 |
| -------- | ----------- | ------------------------------------------------------------------------------------- |
| Type     | name        | the type of pdf object this dictionary describes; if present must use Annot           |
| Subtype  | name        | the type of annotation this dictionary describes                                      |
| Rect     | rectangle   | the annotation rectangle defining the location of the annotation                      |
| Contents | text string | text to be displayed for the annotation                                               |
| Border   | array       | an array specifying the characteristics of the annotation border; e.g., rounded, etc. |

a link annotation represents a hyperlink to a destination in the document
or an action that is to be performed.

here are few more keys that are specific to link annotations:

| key     | type                        | value                                                                         |
| ------- | --------------------------- | ----------------------------------------------------------------------------- |
| Subtype | name                        | the type of annotation this dictionary describes; for a link, it must be Link |
| A       | dictionary                  | an action to be performed when link annotation is activated                   |
| Dest    | an array, name, byte string | a destination to be displayed; not valid if A is already present              |
| PA      | dictionary                  | a URI action associated with this annotation                                  |

here are a few action types:

| action type | description                             |
| ----------- | --------------------------------------- |
| GoTo        | go to a destination in the document     |
| GoToR       | go to a destination in another document |
| GoToE       | go to a destination in an embedded file |
| URI         | resolve a URI                           |

additional entries specific to GoTo actions:

| key | type                        | value                                                                         |
| --- | --------------------------- | ----------------------------------------------------------------------------- |
| S   | name                        | the type of action this dictionary describes; must be GoTo for a go-to action |
| D   | name, byte string, or array | the destination to jump to                                                    |

### destinations

we can use explicit syntax to describe how a page is to be shown. this can be
paired up with link annotations to configure how a page is to be displayed after
heading to the destination using a GoTo action.

| syntax                        | meaning                                                                                        |
| ----------------------------- | ---------------------------------------------------------------------------------------------- |
| \[page /XYZ left top bottom\] | display the page with the coords (left, top) positioned at the upper-left corner of the window |
| \[page /Fit\]                 | display the page with its content magnified to fit the page                                    |
| etc.                          | etc.                                                                                           |

it can also be defined indirectly by using a name object or string,
which is then referred to as named destinations.

### optional content

pdfs have support for showing optional content which can be toggled
dynamically. the switches of these groups are stored in /OCProperties
in the catalog. if absent, every content that is supposed to
be hidden is shown unconditionally. we need to bring in these missing
_switches_ now (the layers have already been copied).

here are a few entries in an optional content group dictionary:

| key  | type        | value                                                                               |
| ---- | ----------- | ----------------------------------------------------------------------------------- |
| Type | name        | the type of pdf object this dictionary describes; must be OCG for optional content  |
| Name | text string | the name of the optional group, suitable for presentation in a viewer's application |

<!-- TODO: add the tutorial vid -->
i'm burnt out. can't write no more. watch the tutorial video.

## implementation

### the final transformation matrix

with page center as $\begin{pmatrix}c_x & c_y & 1\end{pmatrix}$,
translation in $x$-axis as $t_x$,
translation in $y$-axis as $t_y$,
sheet width as $w$,
sheet height as $h$,
scale (both $x$ and $y$) as $s$,
degree of anti-clockwise rotation as $t$,
the final transformation matrix turns out to be

$$
\begin{pmatrix}
1 & 0 & 0 \\
0 & 1 & 0 \\
-c_x & -c_y & 1
\end{pmatrix}
\cdot
\begin{pmatrix}
\cos(t) & \sin(t) & 0 \\
-\sin(t) & \cos(t) & 0 \\
0 & 0 & 1
\end{pmatrix}
\cdot
\begin{pmatrix}
s & 0 & 0 \\
0 & s & 0 \\
0 & 0 & 1
\end{pmatrix}
\cdot
\begin{pmatrix}
1 & 0 & 0 \\
0 & 1 & 0 \\
w/2 + t_x & h/2 + t_y & 1
\end{pmatrix}
$$

which evaluates out to

$$
\begin{pmatrix}
s\cos(t) & s\sin(t) & 0 \\
-s\sin(t) & s\cos(t) & 0 \\
-s\,c_x\cos(t) + s\,c_y\sin(t) + \frac{w}{2} + t_x & -s\,c_x\sin(t) - s\,c_y\cos(t) + \frac{h}{2} + t_y & 1
\end{pmatrix}
$$

it took me three hours to chalk this down. fuck people who though aligning pdfs
at bottom-left corner is a good idea
and people who though applying transformations w.r.t. the bottom-left
corner is a good idea.
(tbh, this is the most viable option since using center might end up
in precision loss.)

### getting the center of a page from its CropBox

we get the center of a page by taking in the page as a QPDFPageObjectHelper
then extract the CropBox and find its center. we also have to apply
rotation (if any) to ensure that the center gets mapped to the actual page
center.

### now we'll try to stamp a page onto the final pdf, with transformation

reference: <https://github.com/qpdf/qpdf/blob/main/examples/pdf-overlay-page.cc>

we need to ensure that we use CropBox instead of TrimBox.
TrimBox is the final remaining product which is left after you trim off
the excess once the page comes out of the printer. we don't want this.
we want the original CropBox. we copy the XObject form into the sheet,
set the MediaBox, write the CTM, and then set the content by adding it
to the graphics state stack. finally, we add this sheet into our final pdf.

this is SOOOOO NON-TRIVIAL. insanely hard. kudos to qpdf devs.

### setting the bg color

we set the bg color using **rg** and draw the box using **re** which is then
filled using **f**.

### importing annotations

our stamps miss link annotations, e.g., the box you see when you hover on a
link. we need to stamp these annotations now. annotations often use a
key called Dest which describes the hyperlink which to follow. now,
if an annotation maps to some part of a page that is later in the document
that hasn't been set up in the output pdf yet, we run into problems.
this is why we first paint the annotations and then finally set up the missing
destinations.

### setting up layers
