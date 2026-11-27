// 00830bc8 FUN_00830bc8 size=106

void FUN_00830bc8(int *param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined1 param_7)

{
  undefined4 uVar1;
  undefined3 in_register_00000005;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  if ((*(byte *)((int)param_1 + 0x17a) & (byte)param_6) != 0) {
    uVar1 = FUN_00830b30(param_1);
    if ((char)uVar1 == '\0') {
      (**(code **)(*param_1 + 0x8c))();
      in_register_00000005 = extraout_var_00;
    }
    else {
      (**(code **)(*param_1 + 0x88))();
      in_register_00000005 = extraout_var;
    }
  }
  if (*(short *)((int)param_1 + 0x172) != 0) {
    (*(code *)param_1[0x5c])
              (param_1[0x5d],param_2,CONCAT31(in_register_00000005,param_3),param_4,param_5,param_6,
               param_7);
  }
  return;
}

