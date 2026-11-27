// 0089d7c0 FUN_0089d7c0 size=455

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d7c0(void)

{
  double in_stack_00000004;
  double in_stack_0000000c;
  double in_stack_00000014;
  double in_stack_0000001c;
  
  if ((((((in_stack_0000001c != in_stack_0000000c) || (in_stack_00000014 != in_stack_00000004)) &&
        ((in_stack_0000001c != in_stack_0000000c || (in_stack_00000014 <= in_stack_00000004)))) &&
       ((in_stack_0000001c != in_stack_0000000c || (in_stack_00000004 <= in_stack_00000014)))) &&
      ((in_stack_0000001c <= in_stack_0000000c || (in_stack_00000014 != in_stack_00000004)))) &&
     ((in_stack_0000000c <= in_stack_0000001c || (in_stack_00000014 != in_stack_00000004)))) {
    if ((in_stack_0000001c <= in_stack_0000000c) || (in_stack_00000014 <= in_stack_00000004)) {
      if ((in_stack_0000000c <= in_stack_0000001c) || (in_stack_00000004 <= in_stack_00000014)) {
        if ((in_stack_0000001c <= in_stack_0000000c) || (in_stack_00000004 <= in_stack_00000014)) {
          if ((in_stack_0000001c < in_stack_0000000c) && (in_stack_00000004 < in_stack_00000014)) {
            fpatan(((float10)in_stack_00000004 - (float10)in_stack_00000014) /
                   ((float10)in_stack_0000000c - (float10)in_stack_0000001c),(float10)1);
          }
        }
        else {
          fpatan(((float10)in_stack_00000004 - (float10)in_stack_00000014) /
                 ((float10)in_stack_0000000c - (float10)in_stack_0000001c),(float10)1);
        }
      }
      else {
        fpatan(((float10)in_stack_00000004 - (float10)in_stack_00000014) /
               ((float10)in_stack_0000000c - (float10)in_stack_0000001c),(float10)1);
      }
    }
    else {
      fpatan(((float10)in_stack_00000004 - (float10)in_stack_00000014) /
             ((float10)in_stack_0000000c - (float10)in_stack_0000001c),(float10)1);
    }
  }
  return;
}

