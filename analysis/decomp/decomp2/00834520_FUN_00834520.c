// 00834520 FUN_00834520 size=136

void FUN_00834520(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined *puVar2;
  int iVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_20 = &LAB_008345a8;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (DAT_008c5b28 == (int *)0x0) {
    piVar1 = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',param_3);
    FUN_00834494(param_1,&local_c);
    puVar2 = &DAT_008345c0;
    iVar3 = local_c;
    FUN_00804cb4(&local_8,3);
    (**(code **)(*piVar1 + 0x38))(piVar1,local_8,*piVar1,param_2,puVar2,iVar3);
  }
  else {
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*DAT_008c5b28 + 0x18))(DAT_008c5b28,param_2);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_008345af;
  puStack_20 = (undefined1 *)0x8345a7;
  FUN_00804958(&local_c,2);
  return;
}

