// 0083c6d8 FUN_0083c6d8 size=205

void FUN_0083c6d8(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00821d2c((int)piVar1);
  if ((char)piVar1[0x6a] != '\0') {
    *(undefined1 *)(piVar1 + 0x6a) = 0;
    FUN_00837d68((int)piVar1,'\0',extraout_ECX);
  }
  FUN_008062d4(piVar1 + 0x5f);
  FUN_00803b84((int *)piVar1[0x5e]);
  if (piVar1[0xc] != 0) {
    FUN_0083d378(piVar1,'\x01');
  }
  if (piVar1[0x60] != 0) {
    (**(code **)(*piVar1 + 0xac))();
  }
  iVar2 = FUN_0083d5b8((int)piVar1);
  while (iVar2 != 0) {
    piVar3 = (int *)FUN_0083d57c((int)piVar1,iVar2 + -1);
    FUN_0083d3e4((int)piVar1,piVar3);
    (**(code **)(*piVar3 + -4))(piVar3,1);
    iVar2 = FUN_0083d5b8((int)piVar1);
  }
  FUN_00803b84((int *)piVar1[0x5c]);
  if (piVar1[99] != 0) {
    FUN_00822bb4(piVar1[99]);
  }
  FUN_00839294(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

