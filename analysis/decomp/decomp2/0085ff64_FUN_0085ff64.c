// 0085ff64 FUN_0085ff64 size=113

void FUN_0085ff64(void)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 *in_stack_00000004;
  undefined8 *in_stack_00000008;
  undefined4 in_stack_0000000c;
  int in_stack_00000010;
  undefined8 *in_stack_00000014;
  
  FastExitMediaState();
  do {
    uVar3 = *in_stack_00000004;
    puVar1 = in_stack_00000004 + 1;
    uVar2 = PackedFloatingSUBR(uVar3,*in_stack_00000008);
    uVar4 = PackedFloatingSUBR(*puVar1,in_stack_00000008[1]);
    uVar2 = PackedFloatingMUL(uVar2,CONCAT44(in_stack_0000000c,in_stack_0000000c));
    uVar4 = PackedFloatingMUL(uVar4,CONCAT44(in_stack_0000000c,in_stack_0000000c));
    in_stack_00000004 = in_stack_00000004 + 2;
    in_stack_00000008 = in_stack_00000008 + 2;
    uVar3 = PackedFloatingADD(uVar2,uVar3);
    uVar2 = PackedFloatingADD(uVar4,*puVar1);
    *in_stack_00000014 = uVar3;
    in_stack_00000014[1] = uVar2;
    in_stack_00000014 = in_stack_00000014 + 2;
    in_stack_00000010 = in_stack_00000010 + -1;
  } while (in_stack_00000010 != 0);
  FastExitMediaState();
  return;
}

