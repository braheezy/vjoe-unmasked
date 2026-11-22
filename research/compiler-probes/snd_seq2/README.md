# redhot/snd_seq2 compiler probes

The C++ experiment in fn_80123F8C.c scored 100% on decomp.me with ProDG 3.9.3 (GCC 2.95.3) and explicit flags `-lang=c++ -O3`, as reported by the user. The target includes a call to fn_8012272C, so local verification should check the relocated call against the original executable before promotion.

Use the same settings for fn_8012371C to independently test loop and global-array code generation.
