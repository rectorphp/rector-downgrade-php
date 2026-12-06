<?php

namespace Rector\Tests\DowngradePhp72\Rector\FuncCall\DowngradePregUnmatchedAsNullConstantRector\Fixture;

final class SkipFirstClassCallable
{
    public function run()
    {
        $callback = preg_match(...);
    }
}
