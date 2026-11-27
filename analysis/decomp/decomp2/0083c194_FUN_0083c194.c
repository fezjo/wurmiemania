// 0083c194 FUN_0083c194 size=156

void FUN_0083c194(int *param_1,int *param_2)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (uint *)0x0;
  puStack_1c = &LAB_0083c230;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  uVar2 = FUN_00803d10(param_2,(int)PTR_PTR_00845b1c);
  if ((char)uVar2 == '\0') {
    FUN_00819a40(param_1,param_2);
  }
  else {
    cVar1 = (**(code **)(*param_1 + 0x50))();
    FUN_00846608(param_2,cVar1);
    FUN_00846740(param_2,(uint *)param_1[0x20]);
    FUN_0083a0ac((int)param_1,&local_8);
    FUN_008464a0(param_2,local_8);
    FUN_00846860(param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                  *(undefined1 *)((int)param_1 + 0x57)));
    (**(code **)(*param_2 + 0x34))();
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0083c237;
  puStack_1c = (undefined1 *)0x83c22f;
  FUN_00804934(&local_8);
  return;
}

