
# YASCL Trustchain
This mini-project provides a fully trustable, independent
YASCL interpreter through which the YASCL seed compiler binary
can be verified by the process of diverse double compiling.

### Running

First we need a copy of YASCL to verify.
``` bash
git clone https://github.com/S1monr3dst0ne07/yascl.git
cd yascl/
```

Then the uapi bindings have to be generated to allow
YASCL to interface with linux.
``` bash
make bindings
```

Checkout the source-code of the latest seed compiler.
``` bash
git checkout $(git rev-list -1 HEAD -- boot/yascl)
cd ..
```

Now the makefile can take over.
This will build the `anchor.out` trusted yascl compiler and compare
it against the seed compiler binary.
``` bash
make
```

And there you go. YASCL is now trustworthy
as long as there is a trustworthy C99 compiler around.



