// 0084bce4 FUN_0084bce4 size=115

void FUN_0084bce4(int *param_1,int param_2)

{
  int iVar1;
  
  if ((-1 < param_2) && (param_1[0x17] != 0)) {
    iVar1 = FUN_0084baa4((int)param_1);
    if (param_2 < iVar1) goto LAB_0084bd0a;
  }
  FUN_008490e0((undefined4 *)PTR_PTR_008c3d38);
LAB_0084bd0a:
  iVar1 = FUN_00819334((undefined4 *)param_1[0x17],param_2);
  FUN_008191d4((int *)param_1[0x17],param_2);
  *(undefined4 *)(iVar1 + 100) = 0;
  *(undefined4 *)(iVar1 + 0x80) = 0;
  *(undefined4 *)(iVar1 + 0x84) = 0;
  if (param_1[0xd] != 0) {
    FUN_00849f08(param_1);
  }
  iVar1 = FUN_0084baa4((int)param_1);
  (**(code **)(*param_1 + 0x3c))(param_1,iVar1 == 0);
  return;
}

