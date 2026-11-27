// 008617a8 FUN_008617a8 size=59

void FUN_008617a8(void)

{
  undefined8 in_MM1;
  undefined8 uVar1;
  undefined8 uVar2;
  uint in_stack_00000004;
  
  if ((DAT_008c33d0 & 1) != 0) {
    uVar1 = PackedFloatingReciprocalSQRAprox(in_MM1,(ulonglong)in_stack_00000004);
    uVar2 = PackedFloatingMUL(uVar1,uVar1);
    uVar2 = PackedFloatingReciprocalSQRIter1(uVar2,(ulonglong)in_stack_00000004);
    PackedFloatingReciprocalIter2(uVar2,uVar1);
    FastExitMediaState();
  }
  return;
}

