// 008208cc FUN_008208cc size=96

void FUN_008208cc(int param_1,int param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  code *pcVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (char *)0x0;
  puStack_18 = &LAB_0082092c;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  pcVar2 = (code *)FUN_00818ad0(param_1);
  uVar3 = extraout_ECX;
  if (pcVar2 != (code *)0x0) {
    cVar1 = (*pcVar2)(param_2,&local_8);
    uVar3 = extraout_ECX_00;
    if (cVar1 != '\0') {
      FUN_0081fe34(*(int *)(param_4 + -4),local_8);
      goto LAB_00820916;
    }
  }
  FUN_0081fef8(*(int *)(param_4 + -4),param_2,uVar3);
LAB_00820916:
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00820933;
  puStack_18 = (undefined1 *)0x82092b;
  FUN_00804934(&local_8);
  return;
}

