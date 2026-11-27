// 008bbc60 FUN_008bbc60 size=427

void FUN_008bbc60(void)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  byte local_110 [256];
  uint *local_10;
  undefined2 local_c;
  undefined2 local_a;
  ushort local_8;
  undefined2 local_6;
  
  puStack_114 = local_110 + 0x10c;
  local_10 = (uint *)0x0;
  puStack_118 = &LAB_008bbe0b;
  uStack_11c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_11c;
  if (DAT_00908561 != '\0') {
    FUN_0080a614();
    FUN_0080a2f0(&local_6,&local_8,&local_a,&local_c,SUB84((double)in_ST0,0),
                 (int)((ulonglong)(double)in_ST0 >> 0x20));
    FUN_00803598((uint)local_6 % 10,(char *)local_110);
    FUN_00804b98((int *)&local_10,local_110);
    FUN_0087783c(*(int *)(DAT_0092cf50 + 0x90),local_10);
    FUN_0086cdb8(*(int **)(DAT_0092cf50 + 0x44),0,extraout_ECX,0x44180000);
    FUN_00803598((uint)(((ulonglong)local_6 / 10) % 10),(char *)local_110);
    FUN_00804b98((int *)&local_10,local_110);
    FUN_0087783c(*(int *)(DAT_0092cf54 + 0x90),local_10);
    FUN_0086cdb8(*(int **)(DAT_0092cf54 + 0x44),0,extraout_ECX_00,0x44150000);
    FUN_00803598((uint)local_8 % 10,(char *)local_110);
    FUN_00804b98((int *)&local_10,local_110);
    FUN_0087783c(*(int *)(DAT_0092cf58 + 0x90),local_10);
    FUN_0086cdb8(*(int **)(DAT_0092cf58 + 0x44),0,extraout_ECX_01,0x441fc000);
    FUN_00803598((uint)(((ulonglong)local_8 / 10) % 10),(char *)local_110);
    FUN_00804b98((int *)&local_10,local_110);
    FUN_0087783c(*(int *)(DAT_0092cf5c + 0x90),local_10);
    FUN_0086cdb8(*(int **)(DAT_0092cf5c + 0x44),0,extraout_ECX_02,0x441cc000);
  }
  *in_FS_OFFSET = uStack_11c;
  puStack_114 = &LAB_008bbe12;
  puStack_118 = (undefined1 *)0x8bbe0a;
  FUN_00804934((int *)&local_10);
  return;
}

