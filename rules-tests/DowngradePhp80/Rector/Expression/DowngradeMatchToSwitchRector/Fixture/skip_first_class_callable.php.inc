<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class SkipFirstClassCallable
{
    public function run($value, $first, $second)
    {
        (match ($value) {
            1 => $first,
            default => $second,
        })->run(...);
    }
}
