// 00808ea4 FUN_00808ea4 size=126

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char FUN_00808ea4(undefined *param_1,undefined1 *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined1 *puVar3;
  undefined1 *puVar4;
  float10 local_14;
  undefined4 local_8;
  
  puVar3 = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_1;
  cVar1 = FUN_0080a16c(param_1,&local_14);
  if (cVar1 == '\0') {
    FUN_00808dd8();
    iVar2 = FUN_00805a68((int)DAT_008c5788);
    cVar1 = FUN_00808e68(DAT_008c5788,iVar2,extraout_ECX,(int)puVar3);
    if (cVar1 == '\0') {
      iVar2 = FUN_00805a68((int)DAT_008c578c);
      cVar1 = FUN_00808e68(DAT_008c578c,iVar2,extraout_ECX_00,(int)puVar4);
      if (cVar1 != '\0') {
        *param_2 = 0;
      }
    }
    else {
      *param_2 = 1;
    }
  }
  else {
    *param_2 = local_14 != (float10)_DAT_00808f24;
  }
  return cVar1;
}

