<?php

namespace Rector\Tests\DowngradePhp74\Rector\Property\DowngradeTypedPropertyRector\Fixture;

use Rector\Tests\DowngradePhp74\Rector\Property\DowngradeTypedPropertyRector\Source\AnotherClass;

class ClassNameNullableTypeClass
{
    private ?AnotherClass $property;
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp74\Rector\Property\DowngradeTypedPropertyRector\Fixture;

use Rector\Tests\DowngradePhp74\Rector\Property\DowngradeTypedPropertyRector\Source\AnotherClass;

class ClassNameNullableTypeClass
{
    /**
     * @var AnotherClass|null
     */
    private $property;
}

?>
