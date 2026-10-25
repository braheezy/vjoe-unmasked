#include "fn_800036E8.h"
void fn_800036E8(void)
{
    Context *context = lbl_803381B0;
    Sequence *sequence = &context->sequence;
    if ((sequence->flags & 3) == 3) {
        int offset = sequence->cursor * 0x20 + 0x10;
        Clip *clip = sequence->clip;
        CameraFrame *frame;
        fn_800050EC(0,0,sequence->mode);
        frame = (CameraFrame *)((unsigned char *)clip + offset);
        fn_80005078(frame->eye.x,frame->eye.y,frame->eye.z,
                     frame->target.x,frame->target.y,frame->target.z);
        lbl_803381B0->angle = -(frame->angle * 3.1415927f / 180.0f);
        lbl_803381B0->field = frame->field;
        sequence->cursor++;
        if (sequence->cursor >= clip->count)
            context->sequence.flags = 0;
    }
}
