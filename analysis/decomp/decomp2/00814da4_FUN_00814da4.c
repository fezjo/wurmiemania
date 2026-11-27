// 00814da4 FUN_00814da4 size=38

undefined4 FUN_00814da4(short *param_1,char param_2)

{
  undefined4 uVar1;
  uint uVar2;
  short asStack_8 [2];
  undefined4 local_4;
  
  if (param_2 == '\0') {
    uVar2 = CONCAT22((short)((uint)param_1 >> 0x10),*param_1) & 0xffff2000;
    return CONCAT31((int3)(uVar2 >> 8),(short)uVar2 == 0x2000);
  }
  uVar1 = FUN_00814d58(param_1,asStack_8,&local_4);
  return uVar1;
}

