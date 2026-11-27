// 0087592c FUN_0087592c size=76

void FUN_0087592c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_1[0x11] != '\0') {
    FUN_00804914("Unbalanced shader application.");
  }
  if ((char)param_1[0xc] != '\0') {
    if (*(int *)(param_1[0xe] + 8) == 0) {
      FUN_00875858(param_1);
    }
    (**(code **)(*param_1 + 0x38))(param_1,param_2,param_3);
  }
  *(undefined1 *)(param_1 + 0x11) = 1;
  return;
}

