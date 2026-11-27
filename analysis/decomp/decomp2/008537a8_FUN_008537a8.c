// 008537a8 FUN_008537a8 size=47

undefined4
FUN_008537a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,int *param_7)

{
  int iVar1;
  
  iVar1 = FUN_00803b54((int *)PTR_DAT_00850328,'\x01',param_3);
  *(undefined4 *)(iVar1 + 4) = param_4;
  *(int *)(iVar1 + 8) = param_7[2];
  iVar1 = FUN_00819188(param_7,iVar1);
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

