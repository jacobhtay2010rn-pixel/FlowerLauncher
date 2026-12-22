// SPDX-License-Identifier: GPL-3.0-only
package io.flower.client.mixin;

import io.flower.client.FlowerClient;
import org.spongepowered.asm.mixin.Mixin;
import org.spongepowered.asm.mixin.injection.At;
import org.spongepowered.asm.mixin.injection.Inject;
import org.spongepowered.asm.mixin.injection.callback.CallbackInfo;
import org.spongepowered.asm.mixin.injection.callback.CallbackInfoReturnable;

/**
 * Explicitly targets the production Fabric intermediary names for Minecraft 1.21.11.
 * The mappings and signatures were inspected from the Fabric Yarn v2 mapping artifact.
 */
@Mixin(targets = "net.minecraft.class_310", remap = false)
public abstract class MinecraftClientMixin {
    @Inject(method = "method_24287()Ljava/lang/String;", at = @At("RETURN"), cancellable = true, remap = false)
    private void flower$windowTitle(CallbackInfoReturnable<String> callback) {
        callback.setReturnValue(FlowerClient.title(callback.getReturnValue()));
    }

    @Inject(method = "method_1523(Z)V", at = @At("HEAD"), remap = false)
    private void flower$frame(boolean tick, CallbackInfo callback) {
        FlowerClient.frame();
    }
}
