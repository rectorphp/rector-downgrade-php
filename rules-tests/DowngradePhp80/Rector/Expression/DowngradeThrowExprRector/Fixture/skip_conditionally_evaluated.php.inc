<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class SkipConditionallyEvaluated
{
    public function run($flag, $value, $other)
    {
        $ok = $flag && ($value ?? throw new \RuntimeException());
        $ok = $flag || ($value ?? throw new \RuntimeException());
        $ok = ($flag and ($value ?? throw new \RuntimeException()));
        $ok = ($flag or ($value ?? throw new \RuntimeException()));
        $ok = $flag ? ($value ?? throw new \RuntimeException()) : $other;
        $ok = $flag ? $other : ($value ?? throw new \RuntimeException());
        $ok = [$other ?? ($value ?? throw new \RuntimeException())];
        $ok = [match ($flag) {
            1 => $value ?? throw new \RuntimeException(),
            default => $other,
        }];
        $ok = [function () use ($value) {
            return [$value ?? throw new \RuntimeException()];
        }];
        $ok = [fn () => [$value ?? throw new \RuntimeException()]];
    }
}

?>
