// 00860080 FUN_00860080 size=185

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_00860080(void)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  uint uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 *in_stack_00000004;
  undefined8 *in_stack_00000008;
  float in_stack_0000000c;
  uint in_stack_00000010;
  undefined8 *in_stack_00000014;
  
  uVar4 = in_stack_00000010 >> 1;
  FastExitMediaState();
  uVar11 = CONCAT44(in_stack_0000000c,in_stack_0000000c);
  puVar3 = in_stack_00000004;
  puVar5 = in_stack_00000008;
  puVar6 = in_stack_00000014;
  do {
    uVar8 = *puVar3;
    puVar1 = puVar3 + 1;
    puVar2 = puVar3 + 2;
    uVar7 = PackedFloatingSUBR(uVar8,*puVar5);
    uVar9 = PackedFloatingSUBR(*puVar1,puVar5[1]);
    uVar10 = PackedFloatingSUBR(*puVar2,puVar5[2]);
    uVar7 = PackedFloatingMUL(uVar7,uVar11);
    uVar9 = PackedFloatingMUL(uVar9,uVar11);
    uVar10 = PackedFloatingMUL(uVar10,uVar11);
    puVar3 = puVar3 + 3;
    puVar5 = puVar5 + 3;
    uVar8 = PackedFloatingADD(uVar7,uVar8);
    uVar7 = PackedFloatingADD(uVar9,*puVar1);
    uVar9 = PackedFloatingADD(uVar10,*puVar2);
    *puVar6 = uVar8;
    puVar6[1] = uVar7;
    puVar6[2] = uVar9;
    puVar6 = puVar6 + 3;
    uVar4 = uVar4 - 1;
  } while (uVar4 != 0);
  FastExitMediaState();
  if ((in_stack_00000010 & 1) == 1) {
    FUN_0085fee8((float *)((int)in_stack_00000004 + in_stack_00000010 * 0xc + -0xc),
                 (float *)((int)in_stack_00000008 + in_stack_00000010 * 0xc + -0xc),
                 (float *)((int)in_stack_00000014 + in_stack_00000010 * 0xc + -0xc),
                 in_stack_0000000c);
  }
  return;
}

