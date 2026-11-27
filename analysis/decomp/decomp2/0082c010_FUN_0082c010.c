// 0082c010 FUN_0082c010 size=54

undefined4 FUN_0082c010(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  
  if (DAT_008c58e8 == 0) {
    return 0;
  }
  uVar1 = FUN_00824988(param_2);
  iVar2 = FUN_00824988(param_1);
  iVar2 = FUN_0082bde4(DAT_008c58e8,iVar2,uVar1);
  return *(undefined4 *)(iVar2 + 4);
}

