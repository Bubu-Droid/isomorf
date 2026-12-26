# notes from adobe pdf reference v1.7

## coordinate systems

the coordinate space is determined by three parameters:

- the location of the origin
- the orientation of the x and y axes
- the lengths of of the units along each axis

the device space is the coordinate system of that particular
device. it varies from device to device and designing a pdf
for a particular device space would result in a can of worms.

this is the reason we define a universal space called the user
space which any device can use to map the pdf into its own
device space before performing operations like printing, editing,
etc. the lengths of units along the axes is set by **UserUnit**.
by default, it is set to 1/72 of an inch (a point). this coordinate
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

the transformation matrices look like \[a b c d e f\]
(basically a flattened version of the homography matrix for affine
transformations).

- translation is specified as \[1 0 0 1 t_x t_y\]
- scaling is specified as \[s_x 0 0 s_y 0 0\]
- rotations are specified as \[cos(t) sin(t) -sin(t) cos(t) 0 0\]
- skewing is specified as \[1 tan(a) tan(b) 1 0 0\]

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

the point system is of the form \[x y 1\],
basically the transposed version of coordinates in
real projective plane which is a bit weird lol. even the
transformation matrix is a transpose of the homography matrix

\[
a b 0
c d 0
e f 1
\]

and the transformation is expressed as

\[x' y' 1\] = \[x y 1\] times the transformation matrix.
but why, lol? the transformations are written as maps from the
transformed coordinate system to the original coordinate system.
why on earth would someone do this, lol?

# graphics state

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
- the operator **Q** pushes a copy of the entire graphics state to
  its former value by popping it from the stack
- the operator **cm** holds the ctm matrix \[a b c d e f\]

there are a bunch of other graphics operators but we don't discuss
about them here.
