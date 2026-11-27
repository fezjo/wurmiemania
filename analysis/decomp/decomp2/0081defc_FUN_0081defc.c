// 0081defc FUN_0081defc size=382

void FUN_0081defc(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  undefined4 extraout_EDX;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int *local_18;
  int *local_14;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_2c = &LAB_0081e0cc;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  puStack_38 = &LAB_0081e081;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  puStack_40 = (undefined1 *)0x81df37;
  local_8 = param_2;
  FUN_0081e9f4((int)param_1,&local_c,0);
  puStack_44 = &LAB_0081e05a;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  iVar5 = 1;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  iVar1 = FUN_00804bf4(local_c);
  local_14 = local_8;
  *(undefined1 *)(param_1 + 0x1e) = 1;
  iVar2 = iVar5;
  while( true ) {
    for (; (iVar5 <= iVar1 && (*(char *)(local_c + -1 + iVar5) != '.')); iVar5 = iVar5 + 1) {
    }
    FUN_00804e54(local_c,iVar2,iVar5 - iVar2,param_1 + 0x1c);
    if (iVar1 < iVar5) break;
    iVar2 = FUN_00803dc4(*local_14);
    puVar3 = (undefined4 *)FUN_00815658(iVar2,(undefined1 *)param_1[0x1c]);
    if (puVar3 == (undefined4 *)0x0) {
      FUN_0081d180((int)param_1,param_1[0x1c],extraout_ECX);
    }
    local_18 = (int *)0x0;
    if (**(char **)*puVar3 == '\a') {
      local_18 = (int *)FUN_0081574c(local_14,puVar3);
    }
    uVar4 = FUN_00803d10(local_18,(int)PTR_PTR_00816b04);
    if ((char)uVar4 == '\0') {
      FUN_0081dee0(uVar4,extraout_EDX,extraout_ECX_00,(int)register0x00000010 + -4);
    }
    local_14 = local_18;
    iVar5 = iVar5 + 1;
    iVar2 = iVar5;
  }
  iVar2 = FUN_00803dc4(*local_14);
  iVar2 = FUN_00815658(iVar2,(undefined1 *)param_1[0x1c]);
  if (iVar2 == 0) {
    *(undefined1 *)(param_1 + 0x1e) = 0;
    (**(code **)(*local_14 + 4))(local_14,param_1);
    *(undefined1 *)(param_1 + 0x1e) = 1;
    if (param_1[0x1c] != 0) {
      FUN_0081d180((int)param_1,param_1[0x1c],extraout_ECX_01);
    }
  }
  else {
    FUN_0081e280(param_1,local_14);
  }
  *in_FS_OFFSET = uStack_48;
  *in_FS_OFFSET = local_3c;
  *in_FS_OFFSET = local_30;
  puStack_28 = &LAB_0081e0d3;
  puStack_2c = (undefined1 *)0x81e0cb;
  FUN_00804934(&local_c);
  return;
}

