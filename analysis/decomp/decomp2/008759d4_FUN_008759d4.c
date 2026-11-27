// 008759d4 FUN_008759d4 size=67

undefined4 FUN_008759d4(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if ((char)param_1[0x11] == '\0') {
    FUN_00804914("Unbalanced shader application.");
  }
  if ((char)param_1[0xc] == '\0') {
    *(undefined1 *)(param_1 + 0x11) = 0;
    uVar1 = 0;
  }
  else {
    uVar1 = (**(code **)(*param_1 + 0x3c))(param_1,param_2);
    if ((char)uVar1 == '\0') {
      *(undefined1 *)(param_1 + 0x11) = 0;
      return uVar1;
    }
  }
  return uVar1;
}

