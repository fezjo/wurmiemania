// 00818558 FUN_00818558 size=255

void FUN_00818558(int *param_1,char param_2,int param_3,char param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_38;
  undefined1 *puStackY_34;
  undefined1 *puStackY_30;
  undefined4 in_stack_ffffffd4;
  undefined4 in_stack_ffffffd8;
  int local_10;
  undefined1 auStack_c [8];
  
  if (param_2 != '\0') {
    puStackY_30 = (undefined1 *)0x81856d;
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffd4,in_stack_ffffffd8);
    param_3 = extraout_ECX;
  }
  puStackY_30 = (undefined1 *)0x818580;
  FUN_00803b54(param_1,'\0',param_3);
  puStackY_30 = (undefined1 *)0x81858c;
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[1] = iVar1;
  puStackY_30 = (undefined1 *)0x81859c;
  FUN_00818444(DAT_008c585c);
  puStackY_34 = &LAB_00818657;
  uStackY_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_38;
  local_10 = param_3;
  if (param_3 == 0) {
    local_10 = *(int *)(DAT_008c585c + 0x20);
  }
  iVar1 = *(int *)(*(int *)(DAT_008c585c + 4) + 8);
  puStackY_30 = auStack_c + 8;
  if (-1 < iVar1 + -1) {
    iVar4 = 0;
    puStackY_30 = auStack_c + 8;
    do {
      iVar2 = FUN_00819334(*(undefined4 **)(DAT_008c585c + 4),iVar4);
      uVar3 = FUN_00817f80(iVar2,local_10);
      if ((char)uVar3 != '\0') {
        FUN_00819188((int *)param_1[1],iVar2);
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if ((param_4 != '\0') && (iVar1 = *(int *)(*(int *)(DAT_008c585c + 4) + 8), -1 < iVar1 + -1)) {
    iVar4 = 0;
    do {
      iVar2 = FUN_00819334(*(undefined4 **)(DAT_008c585c + 4),iVar4);
      if (*(char *)(iVar2 + 0x10) != '\0') {
        FUN_00819188((int *)param_1[1],iVar2);
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStackY_38;
  puStackY_30 = &LAB_0081865e;
  puStackY_34 = (undefined1 *)0x818656;
  FUN_008184fc(DAT_008c585c);
  return;
}

