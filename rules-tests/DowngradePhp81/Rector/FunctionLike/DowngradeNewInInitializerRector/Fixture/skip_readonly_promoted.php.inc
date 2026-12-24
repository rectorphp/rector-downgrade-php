<?php

namespace Rector\Tests\DowngradePhp81\Rector\FunctionLike\DowngradeNewInInitializerRector\Fixture;

class SkipReadonlyPromoted
{
    public function __construct(
        private readonly Logger $logger = new NullLogger(),
    ) {
    }
}

?>
