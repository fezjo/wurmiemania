// 00833e90 FUN_00833e90 size=105

void FUN_00833e90(int *param_1,int param_2)

{
  byte bVar1;
  char cVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  if (((*(short *)(param_2 + 4) == 0xd) && (*(char *)((int)param_1 + 0x212) != '\0')) ||
     ((*(short *)(param_2 + 4) == 0x1b && (*(char *)((int)param_1 + 0x211) != '\0')))) {
    bVar1 = FUN_008508f0(*(uint *)(param_2 + 8));
    if ((DAT_00833efc == bVar1) &&
       (cVar2 = FUN_00803d80(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),DAT_00833efc),
                             extraout_ECX), cVar2 != '\0')) {
      FUN_00803d80(param_1,extraout_EDX_00,extraout_ECX_00);
      *(undefined4 *)(param_2 + 0xc) = 1;
      return;
    }
  }
  FUN_0083fd04((int)param_1,param_2);
  return;
}

