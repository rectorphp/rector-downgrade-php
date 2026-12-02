<?php

namespace Rector\Tests\DowngradePhp74\Rector\Array_\DowngradeArraySpreadRector\Fixture;

use Rector\Tests\DowngradePhp74\Rector\Array_\DowngradeArraySpreadRector\Source\ParentWithRelativeConstant;

final class SkipPropertyDefaultSpread extends ParentWithRelativeConstant
{
    private $items = [...self::USES_SELF];

    public function run($items = [...self::USES_SELF])
    {
    }
}

?>
